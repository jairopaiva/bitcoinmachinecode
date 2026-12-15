/* test_undo_repair.c -- verify bmc_undo_repair detects and atomically recovers
 * zeroed undo.idx slots across both v1 (UNDO_TAG) and v2 (UNDO_TAG_V2) runs
 * without disturbing intact neighboring heights. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include "test_tmpdir.h"

typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;

typedef int (*undo_cb_t)(void*, const u8*, u32, u64, u32, u8, const u8*, unsigned short);
extern void undo_set_compact(int mode);
extern long undo_begin(long height);
extern long undo_append_record(long height, const u8* txid, u32 index, u64 value,
                               u32 uh, u8 cb, const u8* script, unsigned short slen);
extern long undo_commit(long height);
extern int  undo_exists(long height);
extern long undo_replay(long height, undo_cb_t cb, void* ctx);
extern void undo_close_current(void);

long utxo_lsm_get(void* st, const u8 txid[32], u32 idx, u64* v, u32* h, u8* cb, u8* sc, unsigned short* sl){
    (void)st;(void)txid;(void)idx;(void)v;(void)h;(void)cb;(void)sc;(void)sl; return 0;
}
long utxo_lsm_del(void* st, const u8 txid[32], u32 idx){
    (void)st;(void)txid;(void)idx; return 0;
}

static int fails = 0;
static void ck(const char* l, int c){ printf("%s %s\n", c ? "ok  :" : "FAIL:", l); if (!c) fails++; }

static long g_cb_count = 0;
static u64  g_cb_valsum = 0;
static int count_cb(void* ctx, const u8* txid, u32 index, u64 value, u32 uh,
                    u8 cb, const u8* script, unsigned short slen){
    (void)ctx; (void)txid; (void)index; (void)uh; (void)cb; (void)script; (void)slen;
    g_cb_count++;
    g_cb_valsum += value;
    return 1;
}

static int run_tool(const char* bin, const char* dir, const char* mode){
    pid_t pid = fork();
    if (pid < 0) return -1;
    if (pid == 0){
        execl(bin, bin, dir, mode, (char*)NULL);
        _exit(127);
    }
    int st = 0;
    if (waitpid(pid, &st, 0) != pid) return -1;
    return WIFEXITED(st) ? WEXITSTATUS(st) : -1;
}

static void zero_slot(long h){
    int fd = open("undo.idx", O_RDWR);
    if (fd < 0){ perror("open undo.idx"); exit(1); }
    u8 z[16] = {0};
    if (pwrite(fd, z, 16, (off_t)(h + 1) * 16) != 16){ perror("pwrite"); exit(1); }
    close(fd);
}

int main(void){
    char orig_cwd[4096];
    if (!getcwd(orig_cwd, sizeof orig_cwd)){ perror("getcwd"); return 1; }
    char tool_bin[4200];
    snprintf(tool_bin, sizeof tool_bin, "%s/daemon/bmc_undo_repair", orig_cwd);
    if (access(tool_bin, X_OK) != 0){
        snprintf(tool_bin, sizeof tool_bin, "%s/../daemon/bmc_undo_repair", orig_cwd);
    }
    ck("bmc_undo_repair binary is executable", access(tool_bin, X_OK) == 0);

    tt_isolate();
    const char* wd = tt_workdir();

    /* Write heights 0..5: heights 0..3 in v1 (UNDO_TAG), heights 4..5 in v2 (UNDO_TAG_V2) */
    u8 p2wpkh[22] = { 0x00, 0x14, 1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20 };
    for (long h = 0; h <= 5; h++){
        undo_set_compact(h >= 4 ? 1 : 0);
        ck("undo_begin succeeds", undo_begin(h) == 1);
        for (int i = 0; i < (int)(h + 1); i++){
            u8 txid[32];
            memset(txid, (int)(h * 16 + i + 1), 32);
            ck("undo_append_record succeeds",
               undo_append_record(h, txid, (u32)i, (u64)(1000 * (h + 1) + i), (u32)h, 0, p2wpkh, sizeof p2wpkh) == 1);
        }
        ck("undo_commit succeeds", undo_commit(h) == 1);
    }
    undo_close_current();

    /* Healthy check passes */
    ck("--check passes on clean undo.idx", run_tool(tool_bin, wd, "--check") == 0);

    /* Zero out height 2 (v1 UNDO_TAG) and height 4 (v2 UNDO_TAG_V2) */
    zero_slot(2);
    zero_slot(4);
    ck("height 2 slot is now absent", undo_exists(2) == 0);
    ck("height 4 slot is now absent", undo_exists(4) == 0);

    /* --check must detect missing slots and NOT modify undo.idx */
    ck("--check returns non-zero when slots are missing", run_tool(tool_bin, wd, "--check") == 1);
    ck("--check leaves height 2 untouched", undo_exists(2) == 0);
    ck("--check leaves height 4 untouched", undo_exists(4) == 0);

    /* --repair must recover both v1 and v2 slots cleanly */
    ck("--repair recovers both missing slots and exits 0", run_tool(tool_bin, wd, "--repair") == 0);
    ck("height 2 restored in undo.idx", undo_exists(2) == 1);
    ck("height 4 restored in undo.idx", undo_exists(4) == 1);

    /* Verify exact replayed record count and values for both repaired heights */
    g_cb_count = 0; g_cb_valsum = 0;
    long r2 = undo_replay(2, count_cb, NULL);
    ck("repaired height 2 replays 3 exact records", r2 == 3 && g_cb_count == 3 && g_cb_valsum == (3000 + 3001 + 3002));

    g_cb_count = 0; g_cb_valsum = 0;
    long r4 = undo_replay(4, count_cb, NULL);
    ck("repaired height 4 replays 5 exact records", r4 == 5 && g_cb_count == 5 && g_cb_valsum == (5000 + 5001 + 5002 + 5003 + 5004));

    /* Post-repair --check returns 0 */
    ck("post-repair --check passes cleanly", run_tool(tool_bin, wd, "--check") == 0);

    return fails ? 1 : 0;
}
