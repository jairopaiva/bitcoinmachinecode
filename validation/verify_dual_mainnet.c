/* validation/verify_dual_mainnet.c -- Replay real mainnet blocks from bmc's
 * archive through Bitcoin Core v32.1 libbitcoinkernel.so via ks_init(KS_MODE_DUAL).
 *
 * Usage:
 *   verify_dual_mainnet <libbitcoinkernel.so> <bmc_mainnet_dir> <max_blocks|0=all> [kernel_dir]
 *
 * Verifies 0 consensus divergences across real historical Bitcoin mainnet blocks
 * starting from height 0 (genesis) (or resuming from kernel_dir's existing tip). */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <time.h>
#include "kernel_shadow.h"

static double now_sec(void){
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + (double)ts.tv_nsec * 1e-9;
}

static void log_milestone(long h, double elapsed){
    const char* name = NULL;
    if (h == 173805)      name = "BIP16 (P2SH)";
    else if (h == 227931) name = "BIP34 (Height in coinbase)";
    else if (h == 363725) name = "BIP66 (Strict DER)";
    else if (h == 388381) name = "BIP65 (CLTV)";
    else if (h == 419328) name = "BIP68/112/113 (CSV)";
    else if (h == 481824) name = "BIP141/143/144 (SegWit)";
    else if (h == 709632) name = "BIP340/341/342 (Taproot)";
    if (name){
        fprintf(stderr, "  [MILESTONE] height=%ld %s PASSED (0 divergences, %.1fs)\n",
                h, name, elapsed);
        fflush(stderr);
    }
}

int main(int argc, char** argv){
    if (argc < 4){
        fprintf(stderr, "Usage: %s <libbitcoinkernel.so> <bmc_mainnet_dir> <max_blocks|0=all> [kernel_dir]\n", argv[0]);
        return 2;
    }
    const char* lib_path = argv[1];
    const char* bmc_dir  = argv[2];
    long max_blocks = atol(argv[3]);

    char ktmp[512];
    int owns_tmp = 0;
    if (argc >= 5 && argv[4][0]){
        snprintf(ktmp, sizeof ktmp, "%s", argv[4]);
        (void)mkdir(ktmp, 0755);
    } else {
        snprintf(ktmp, sizeof ktmp, "/tmp/bmc_dual_mainnet_XXXXXX");
        if (!mkdtemp(ktmp)){ perror("mkdtemp"); return 1; }
        owns_tmp = 1;
    }

    if (!ks_init(KS_MODE_DUAL, lib_path, "main", ktmp, 1)){
        ks_stats_t st; ks_get_stats(&st);
        fprintf(stderr, "FAIL: ks_init failed: %s\n", st.last_error);
        return 1;
    }

    char idx_path[640];
    snprintf(idx_path, sizeof idx_path, "%s/index.dat", bmc_dir);
    int ifd = open(idx_path, O_RDONLY);
    if (ifd < 0){ perror(idx_path); ks_shutdown(); return 1; }

    struct stat ist;
    if (fstat(ifd, &ist) != 0 || ist.st_size < 48){
        fprintf(stderr, "FAIL: empty or unreadable %s\n", idx_path);
        close(ifd); ks_shutdown(); return 1;
    }
    long total_in_archive = (long)(ist.st_size / 48);
    if (max_blocks <= 0 || max_blocks > total_in_archive) max_blocks = total_in_archive;

    long start_h = 0;
    long existing_tip = -1;
    unsigned char existing_hash[32];
    if (ks_get_tip(&existing_tip, existing_hash) && existing_tip >= 0){
        start_h = existing_tip + 1;
        fprintf(stderr, "Resuming kernel_shadow from existing tip=%ld -> target=%ld\n",
                existing_tip, max_blocks - 1);
    } else {
        fprintf(stderr, "Starting full dual-engine replay: heights 0..%ld (%ld blocks) using %s\n",
                max_blocks - 1, max_blocks, ktmp);
    }
    fflush(stderr);

    int bfd = -1;
    uint32_t cur_fno = 0xffffffffu;
    size_t bcap = 8u << 20;
    unsigned char* blk = malloc(bcap);
    if (!blk){ close(ifd); ks_shutdown(); return 1; }

    double t0 = now_sec();
    long checked = 0;
    long last_h = existing_tip;
    unsigned char last_idx_hash[32];
    memset(last_idx_hash, 0, sizeof last_idx_hash);

    for (long h = start_h; h < max_blocks; h++){
        unsigned char rec[48];
        if (pread(ifd, rec, 48, (off_t)h * 48) != 48) break;
        uint32_t fno = 0, dsz = 0;
        uint64_t dpos = 0;
        memcpy(last_idx_hash, rec, 32);
        memcpy(&fno, rec + 32, 4);
        memcpy(&dpos, rec + 36, 8);
        memcpy(&dsz, rec + 44, 4);
        if (dsz < 80) break;
        if (dsz > bcap){
            bcap = dsz;
            unsigned char* nb = realloc(blk, bcap);
            if (!nb){ fprintf(stderr, "OOM\n"); return 1; }
            blk = nb;
        }
        if (bfd < 0 || cur_fno != fno){
            if (bfd >= 0) close(bfd);
            char bpath[640];
            snprintf(bpath, sizeof bpath, "%s/blk%05u.dat", bmc_dir, fno);
            bfd = open(bpath, O_RDONLY);
            if (bfd < 0){ perror(bpath); break; }
            cur_fno = fno;
        }
        if (pread(bfd, blk, dsz, (off_t)(dpos + 8ULL)) != (ssize_t)dsz){
            fprintf(stderr, "short block read at h=%ld\n", h);
            break;
        }
        int ok = ks_check_block(h, blk, dsz, 1);
        if (!ok){
            fprintf(stderr, "FATAL: consensus divergence at height %ld!\n", h);
            ks_shutdown();
            return 1;
        }
        checked++;
        last_h = h;
        log_milestone(h, now_sec() - t0);
        if ((h > 0 && (h % 10000) == 0) || h == max_blocks - 1){
            double el = now_sec() - t0;
            fprintf(stderr, "  progress: height=%ld/%ld (checked=%ld) in %.1fs (%.1f blk/s)\n",
                    h, max_blocks - 1, checked, el, el > 0 ? (double)checked / el : 0.0);
            fflush(stderr);
        }
    }

    int tip_ok = 1;
    long final_tip_h = -1;
    unsigned char final_tip_hash[32];
    memset(final_tip_hash, 0, sizeof final_tip_hash);
    if (ks_get_tip(&final_tip_h, final_tip_hash)){
        if (final_tip_h != last_h){
            fprintf(stderr, "FATAL: kernel final tip height %ld != archive tip %ld\n", final_tip_h, last_h);
            tip_ok = 0;
        } else if (checked > 0 && memcmp(final_tip_hash, last_idx_hash, 32) != 0){
            fprintf(stderr, "FATAL: kernel final tip hash mismatch at height %ld\n", final_tip_h);
            tip_ok = 0;
        }
    }

    double elapsed = now_sec() - t0;
    ks_stats_t st; ks_get_stats(&st);
    printf("DUAL_MAINNET_%s: tip=%ld checked=%llu agreed=%llu divergences=%llu elapsed=%.2fs rate=%.1f blk/s\n",
           (st.divergences == 0 && tip_ok && last_h == max_blocks - 1) ? "PASS" : "FAIL",
           last_h,
           (unsigned long long)st.blocks_checked,
           (unsigned long long)st.blocks_agreed,
           (unsigned long long)st.divergences,
           elapsed, elapsed > 0 ? (double)checked / elapsed : 0.0);

    if (bfd >= 0) close(bfd);
    close(ifd);
    free(blk);
    ks_shutdown();

    if (owns_tmp){
        char rmcmd[600];
        snprintf(rmcmd, sizeof rmcmd, "rm -rf '%s'", ktmp);
        if (system(rmcmd) != 0) {}
    }
    return (st.divergences == 0 && tip_ok && last_h == max_blocks - 1) ? 0 : 1;
}
