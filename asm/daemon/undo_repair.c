/* daemon/undo_repair.c -- verify and repair undo.idx against rev*.dat runs.
 *
 * Scans undo.idx over [from, to] (default [0, tip]) and verifies every slot:
 *   - non-zero slots point to an existing rev%05u.dat within file bounds;
 *   - missing/zeroed slots are searched between the nearest valid neighbor
 *     slots in rev*.dat (supporting v1 UNDO_TAG, v2 UNDO_TAG_V2, and v3
 *     UNDO_TAG_V3 runs). When a complete run whose END marker matches height h
 *     is found (and whose record count matches block h's non-coinbase input
 *     count when index.dat + blk*.dat are available), --repair atomically
 *     restores the 16-byte undo.idx slot with pwrite + bmc_fsync_durable.
 *
 * Usage:
 *   bmc_undo_repair <chaindir> [--check | --repair] [--from <h>] [--to <h>]
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include "undo_store.h"

typedef struct {
    unsigned file;
    unsigned long long off;
    unsigned tag;
} raw_slot_t;

static int read_raw_slot(int ifd, long h, raw_slot_t* out){
    unsigned char e[16];
    ssize_t r = pread(ifd, e, 16, (off_t)(h + 1) * 16);
    if (r != 16) return 0;
    memcpy(&out->file, e, 4);
    memcpy(&out->off, e + 4, 8);
    memcpy(&out->tag, e + 12, 4);
    return (out->tag == UNDO_TAG || out->tag == UNDO_TAG_V2 || out->tag == UNDO_TAG_V3) ? 1 : 0;
}

static const char* tag_name(unsigned tag){
    if (tag == UNDO_TAG) return "UNDO";
    if (tag == UNDO_TAG_V2) return "UND2";
    if (tag == UNDO_TAG_V3) return "UND3";
    return "NONE";
}

/* Scan one slice [start_off, end_off) of rev%05u.dat assuming format `fmt_tag`
 * (UNDO_TAG, UNDO_TAG_V2, or UNDO_TAG_V3) looking for a complete run whose
 * END marker carries height `target_h`. Returns 1 if found and fills
 * *out_run_off and *out_recs; 0 otherwise. */
static int scan_rev_slice(unsigned file_no, unsigned long long start_off,
                          unsigned long long end_off, unsigned fmt_tag,
                          long target_h, unsigned long long* out_run_off,
                          long* out_recs){
    if (end_off <= start_off) return 0;
    unsigned long long span = end_off - start_off;
    if (span > (256ULL << 20)) return 0; /* safety cap */

    char rname[32];
    us_rev_name(rname, file_no);
    int rfd = open(rname, O_RDONLY);
    if (rfd < 0) return 0;

    unsigned char* buf = (unsigned char*)malloc((size_t)span);
    if (!buf){ close(rfd); return 0; }
    size_t got = 0;
    while (got < (size_t)span){
        ssize_t r = pread(rfd, buf + got, (size_t)span - got, (off_t)(start_off + got));
        if (r <= 0) break;
        got += (size_t)r;
    }
    close(rfd);
    if (got != (size_t)span){ free(buf); return 0; }

    size_t pos = 0;
    size_t run_start = 0;
    long recs = 0;
    unsigned char sctmp[UNDO_REC_MAXSCRIPT];
    int found = 0;

    if (fmt_tag == UNDO_TAG){
        while (pos < got){
            if (got - pos < UNDO_REC_HDR) break;
            if (us_is_end(buf + pos)){
                unsigned long long eh = 0;
                memcpy(&eh, buf + pos + 36, 8);
                pos += UNDO_REC_HDR;
                if (eh == (unsigned long long)target_h){
                    *out_run_off = start_off + run_start;
                    *out_recs = recs;
                    found = 1;
                    break;
                }
                run_start = pos;
                recs = 0;
                continue;
            }
            unsigned short slen = 0;
            memcpy(&slen, buf + pos + 49, 2);
            if (slen > UNDO_REC_MAXSCRIPT) break;
            size_t step = (size_t)UNDO_REC_HDR + (size_t)slen;
            if (got - pos < step) break;
            pos += step;
            recs++;
        }
    } else if (fmt_tag == UNDO_TAG_V2){
        while (pos < got){
            unsigned char rtag = buf[pos];
            if (rtag == 0x00){
                unsigned long long eh = 0;
                size_t c = us_get_uvarint(buf + pos + 1, got - pos - 1, &eh);
                if (!c) break;
                pos += 1 + c;
                if (eh == (unsigned long long)target_h){
                    *out_run_off = start_off + run_start;
                    *out_recs = recs;
                    found = 1;
                    break;
                }
                run_start = pos;
                recs = 0;
                continue;
            }
            if (rtag != 0x01) break;
            size_t p = pos + 1;
            if (got - p < 32) break;
            p += 32;
            unsigned long long idx = 0, val = 0, hcb = 0;
            size_t c1 = us_get_uvarint(buf + p, got - p, &idx); if (!c1) break; p += c1;
            size_t c2 = us_get_uvarint(buf + p, got - p, &val); if (!c2) break; p += c2;
            size_t c3 = us_get_uvarint(buf + p, got - p, &hcb); if (!c3) break; p += c3;
            unsigned short slen = 0;
            size_t cs = us_decompress_script(buf + p, got - p, sctmp, &slen);
            if (cs == 0 || cs == (size_t)-1) break;
            p += cs;
            pos = p;
            recs++;
        }
    } else if (fmt_tag == UNDO_TAG_V3){
        while (pos < got){
            unsigned char rtag = buf[pos];
            if (rtag == 0x00 || rtag == 0x02){
                unsigned long long eh = 0;
                size_t c = us_get_uvarint(buf + pos + 1, got - pos - 1, &eh);
                if (!c) break;
                size_t end_len = 1 + c + (rtag == 0x02 ? 4u : 0u);
                if (got - pos < end_len) break;
                int crc_ok = 1;
                if (rtag == 0x02 && eh == (unsigned long long)target_h){
                    uint32_t want_crc = 0;
                    memcpy(&want_crc, buf + pos + 1 + c, 4);
                    unsigned char bhash32[32];
                    (void)us_block_hash_at(target_h, bhash32);
                    uint32_t body_crc = bmc_crc32c(buf + run_start, pos - run_start);
                    uint32_t got_crc = us_v3_finalize_crc(body_crc, target_h, bhash32);
                    if (got_crc != want_crc) crc_ok = 0;
                }
                pos += end_len;
                if (eh == (unsigned long long)target_h && crc_ok){
                    *out_run_off = start_off + run_start;
                    *out_recs = recs;
                    found = 1;
                    break;
                }
                run_start = pos;
                recs = 0;
                continue;
            }
            if (rtag != 0x01) break;
            size_t p = pos + 1;
            unsigned long long cval = 0, hcb = 0;
            size_t c1 = us_get_uvarint(buf + p, got - p, &cval); if (!c1) break; p += c1;
            size_t c2 = us_get_uvarint(buf + p, got - p, &hcb);  if (!c2) break; p += c2;
            unsigned short slen = 0;
            size_t cs = us_decompress_script(buf + p, got - p, sctmp, &slen);
            if (cs == 0 || cs == (size_t)-1) break;
            p += cs;
            pos = p;
            recs++;
        }
    }

    free(buf);
    return found;
}

static int rev_file_size(unsigned file_no, unsigned long long* out_sz){
    char rname[32];
    us_rev_name(rname, file_no);
    struct stat st;
    if (stat(rname, &st) != 0) return 0;
    *out_sz = (unsigned long long)st.st_size;
    return 1;
}

/* Advance past a single known run starting at `start_off` with format `fmt_tag`.
 * Returns 1 and writes the byte offset immediately after its END marker to
 * *out_after_off, or 0 if not cleanly terminated within `end_off`. */
static int advance_one_run(unsigned file_no, unsigned long long start_off,
                           unsigned long long end_off, unsigned fmt_tag,
                           unsigned long long* out_after_off){
    if (end_off <= start_off) return 0;
    unsigned long long span = end_off - start_off;
    if (span > (256ULL << 20)) return 0;

    char rname[32];
    us_rev_name(rname, file_no);
    int rfd = open(rname, O_RDONLY);
    if (rfd < 0) return 0;

    unsigned char* buf = (unsigned char*)malloc((size_t)span);
    if (!buf){ close(rfd); return 0; }
    size_t got = 0;
    while (got < (size_t)span){
        ssize_t r = pread(rfd, buf + got, (size_t)span - got, (off_t)(start_off + got));
        if (r <= 0) break;
        got += (size_t)r;
    }
    close(rfd);
    if (got != (size_t)span){ free(buf); return 0; }

    size_t pos = 0;
    unsigned char sctmp[UNDO_REC_MAXSCRIPT];
    int ok = 0;
    if (fmt_tag == UNDO_TAG){
        while (pos < got){
            if (got - pos < UNDO_REC_HDR) break;
            if (us_is_end(buf + pos)){ pos += UNDO_REC_HDR; ok = 1; break; }
            unsigned short slen = 0;
            memcpy(&slen, buf + pos + 49, 2);
            if (slen > UNDO_REC_MAXSCRIPT) break;
            size_t step = (size_t)UNDO_REC_HDR + (size_t)slen;
            if (got - pos < step) break;
            pos += step;
        }
    } else if (fmt_tag == UNDO_TAG_V2){
        while (pos < got){
            unsigned char rtag = buf[pos];
            if (rtag == 0x00){
                unsigned long long eh = 0;
                size_t c = us_get_uvarint(buf + pos + 1, got - pos - 1, &eh);
                if (!c) break;
                pos += 1 + c;
                ok = 1;
                break;
            }
            if (rtag != 0x01) break;
            size_t p = pos + 1;
            if (got - p < 32) break;
            p += 32;
            unsigned long long idx = 0, val = 0, hcb = 0;
            size_t c1 = us_get_uvarint(buf + p, got - p, &idx); if (!c1) break; p += c1;
            size_t c2 = us_get_uvarint(buf + p, got - p, &val); if (!c2) break; p += c2;
            size_t c3 = us_get_uvarint(buf + p, got - p, &hcb); if (!c3) break; p += c3;
            unsigned short slen = 0;
            size_t cs = us_decompress_script(buf + p, got - p, sctmp, &slen);
            if (cs == 0 || cs == (size_t)-1) break;
            pos = p + cs;
        }
    } else if (fmt_tag == UNDO_TAG_V3){
        while (pos < got){
            unsigned char rtag = buf[pos];
            if (rtag == 0x00 || rtag == 0x02){
                unsigned long long eh = 0;
                size_t c = us_get_uvarint(buf + pos + 1, got - pos - 1, &eh);
                if (!c) break;
                size_t end_len = 1 + c + (rtag == 0x02 ? 4u : 0u);
                if (got - pos < end_len) break;
                pos += end_len;
                ok = 1;
                break;
            }
            if (rtag != 0x01) break;
            size_t p = pos + 1;
            unsigned long long cval = 0, hcb = 0;
            size_t c1 = us_get_uvarint(buf + p, got - p, &cval); if (!c1) break; p += c1;
            size_t c2 = us_get_uvarint(buf + p, got - p, &hcb);  if (!c2) break; p += c2;
            unsigned short slen = 0;
            size_t cs = us_decompress_script(buf + p, got - p, sctmp, &slen);
            if (cs == 0 || cs == (size_t)-1) break;
            pos = p + cs;
        }
    }
    free(buf);
    if (ok) *out_after_off = start_off + pos;
    return ok;
}

/* Try to locate block h's intact run in rev*.dat using its nearest valid
 * neighbors in undo.idx. Returns 1 on verified recovery match. */
static int recover_missing_slot(int ifd, long h, long max_h, raw_slot_t* recovered, long* out_recs){
    raw_slot_t prev_s = {0, 0, 0}, next_s = {0, 0, 0};
    int have_prev = 0, have_next = 0;

    for (long p = h - 1; p >= 0 && h - p <= 64; p--){
        if (read_raw_slot(ifd, p, &prev_s)){ have_prev = 1; break; }
    }
    for (long n = h + 1; n <= max_h && n - h <= 64; n++){
        if (read_raw_slot(ifd, n, &next_s)){ have_next = 1; break; }
    }
    if (!have_prev && !have_next) return 0;

    unsigned cand_tags[3] = {0, 0, 0};
    int ntags = 0;
    if (have_prev) cand_tags[ntags++] = prev_s.tag;
    if (have_next && (!have_prev || next_s.tag != prev_s.tag)) cand_tags[ntags++] = next_s.tag;
    unsigned all_tags[3] = { UNDO_TAG, UNDO_TAG_V2, UNDO_TAG_V3 };
    for (int i = 0; i < 3; i++){
        int seen = 0;
        for (int j = 0; j < ntags; j++) if (cand_tags[j] == all_tags[i]) seen = 1;
        if (!seen && ntags < 3) cand_tags[ntags++] = all_tags[i];
    }

    /* Candidate (file, start_off, end_off) ranges to scan. Advance past prev_s
     * using prev_s.tag first so mixed v1/v2/v3 transitions in the same rev file
     * start cleanly at the first byte of the missing run. */
    struct { unsigned file; unsigned long long s, e; } ranges[3];
    int nranges = 0;
    if (have_prev && have_next && prev_s.file == next_s.file && next_s.off > prev_s.off){
        unsigned long long s_off = prev_s.off;
        unsigned long long after = 0;
        if (advance_one_run(prev_s.file, prev_s.off, next_s.off, prev_s.tag, &after) && after < next_s.off)
            s_off = after;
        ranges[nranges].file = prev_s.file;
        ranges[nranges].s = s_off;
        ranges[nranges].e = next_s.off;
        nranges++;
    } else {
        if (have_prev){
            unsigned long long fsz = 0;
            if (rev_file_size(prev_s.file, &fsz) && fsz > prev_s.off){
                unsigned long long s_off = prev_s.off;
                unsigned long long after = 0;
                if (advance_one_run(prev_s.file, prev_s.off, fsz, prev_s.tag, &after) && after < fsz)
                    s_off = after;
                ranges[nranges].file = prev_s.file;
                ranges[nranges].s = s_off;
                ranges[nranges].e = fsz;
                nranges++;
            }
        }
        if (have_next && (!have_prev || next_s.file != prev_s.file)){
            if (next_s.off > 0){
                ranges[nranges].file = next_s.file;
                ranges[nranges].s = 0;
                ranges[nranges].e = next_s.off;
                nranges++;
            }
        }
    }

    /* If index.dat + blk*.dat exist, cross-check exact non-coinbase input count */
    us_outpt_t* pts = NULL;
    long expected_inputs = us_extract_block_outpoints(h, &pts);
    free(pts);

    for (int r = 0; r < nranges; r++){
        for (int t = 0; t < ntags; t++){
            unsigned long long run_off = 0;
            long recs = 0;
            if (scan_rev_slice(ranges[r].file, ranges[r].s, ranges[r].e,
                               cand_tags[t], h, &run_off, &recs)){
                if (expected_inputs >= 0 && recs != expected_inputs) continue;
                recovered->file = ranges[r].file;
                recovered->off  = run_off;
                recovered->tag  = cand_tags[t];
                *out_recs = recs;
                return 1;
            }
        }
    }
    return 0;
}

int main(int argc, char** argv){
    if (argc < 2){
        fprintf(stderr, "Usage: %s <chaindir> [--check | --repair] [--from <h>] [--to <h>]\n", argv[0]);
        return 2;
    }
    const char* chaindir = argv[1];
    int do_repair = 0;
    long from_h = 0, to_h = -1;
    for (int i = 2; i < argc; i++){
        if (strcmp(argv[i], "--repair") == 0) do_repair = 1;
        else if (strcmp(argv[i], "--check") == 0) do_repair = 0;
        else if (strcmp(argv[i], "--from") == 0 && i + 1 < argc) from_h = atol(argv[++i]);
        else if (strcmp(argv[i], "--to") == 0 && i + 1 < argc) to_h = atol(argv[++i]);
        else {
            fprintf(stderr, "Unknown argument: %s\n", argv[i]);
            return 2;
        }
    }

    if (chdir(chaindir) != 0){ perror("chdir"); return 1; }

    int ifd = open(UNDO_IDX_FILE, do_repair ? O_RDWR : O_RDONLY);
    if (ifd < 0){ perror(UNDO_IDX_FILE); return 1; }

    struct stat ist;
    if (fstat(ifd, &ist) != 0 || ist.st_size < 16){
        fprintf(stderr, "[undo-repair] FATAL: %s missing or truncated\n", UNDO_IDX_FILE);
        close(ifd);
        return 1;
    }
    unsigned char hdr[16];
    if (pread(ifd, hdr, 16, 0) != 16){ perror("pread hdr"); close(ifd); return 1; }
    unsigned magic = 0, cur_file = 0;
    memcpy(&magic, hdr, 4);
    memcpy(&cur_file, hdr + 4, 4);
    if (magic != UNDO_MAGIC){
        fprintf(stderr, "[undo-repair] FATAL: bad undo.idx magic 0x%08x\n", magic);
        close(ifd);
        return 1;
    }

    long max_idx_h = (long)(ist.st_size / 16) - 2;
    if (to_h < 0 || to_h > max_idx_h) to_h = max_idx_h;
    if (from_h < 0) from_h = 0;
    if (to_h < from_h){
        fprintf(stderr, "[undo-repair] empty height range [%ld, %ld]\n", from_h, to_h);
        close(ifd);
        return 0;
    }

    long checked = 0, missing = 0, bad_bounds = 0, recovered_cnt = 0, repaired_cnt = 0;
    for (long h = from_h; h <= to_h; h++){
        checked++;
        raw_slot_t s;
        if (read_raw_slot(ifd, h, &s)){
            unsigned long long fsz = 0;
            if (!rev_file_size(s.file, &fsz) || s.off >= fsz){
                bad_bounds++;
                fprintf(stderr, "[undo-repair] BAD_BOUNDS height=%ld file=rev%05u.dat off=%llu fsz=%llu\n",
                        h, s.file, s.off, fsz);
            }
            continue;
        }
        missing++;
        raw_slot_t rec;
        long recs = 0;
        if (recover_missing_slot(ifd, h, max_idx_h, &rec, &recs)){
            recovered_cnt++;
            fprintf(stderr, "[undo-repair] RECOVERABLE height=%ld file=rev%05u.dat off=%llu tag=%s recs=%ld\n",
                    h, rec.file, rec.off, tag_name(rec.tag), recs);
            if (do_repair){
                unsigned char slot[16];
                memcpy(slot, &rec.file, 4);
                memcpy(slot + 4, &rec.off, 8);
                memcpy(slot + 12, &rec.tag, 4);
                if (pwrite(ifd, slot, 16, (off_t)(h + 1) * 16) != 16){
                    perror("pwrite undo.idx");
                    close(ifd);
                    return 1;
                }
                repaired_cnt++;
            }
        } else {
            fprintf(stderr, "[undo-repair] UNRECOVERABLE height=%ld (no intact run found in neighbor rev*.dat)\n", h);
        }
    }

    if (do_repair && repaired_cnt > 0){
        if (bmc_fsync_durable(ifd) != 0){
            perror("fsync undo.idx");
            close(ifd);
            return 1;
        }
    }
    close(ifd);

    long remaining_missing = missing - repaired_cnt;
    printf("[undo-repair] mode=%s range=[%ld,%ld] checked=%ld missing=%ld recoverable=%ld repaired=%ld bad_bounds=%ld\n",
           do_repair ? "repair" : "check", from_h, to_h, checked, missing, recovered_cnt, repaired_cnt, bad_bounds);
    return (remaining_missing == 0 && bad_bounds == 0) ? 0 : 1;
}
