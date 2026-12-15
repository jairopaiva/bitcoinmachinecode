# Continuous Adversarial Fuzzing Attestation

Dated, evidence-backed ledger of continuous assembly-native and C adversarial fuzzing
for Bitcoin Machine Code (`bmc`), complementing [`docs/PARITY_ATTESTATION.md`](../PARITY_ATTESTATION.md).

## Latest Cumulative Snapshot

- **Updated (UTC):** `2026-12-15T05:59:09Z`
- **Campaign Start (UTC):** `2026-11-28T06:43:09Z`
- **Commit Verified:** `6385388e` (`v0.9.0`)
- **Primary Runner (Linux x86-64):** `Linux x86_64` (`bmc-fuzz.service`, `6 workers`, `Nice=19`, `IOSchedulingClass=idle`)
- **Secondary Runner (macOS ARM64):** `Darwin arm64` (`com.bmc.fuzz` LaunchAgent, `6 workers`, `Nice=19`, native Apple Silicon AArch64 + ASan/UBSan, updated `2026-12-15T05:49:13Z` at commit `6385388e`)
- **Fuzzing Engine:** `Clang libFuzzer (coverage-guided) + Core qa-assets + PROT_NONE + ABI Poison`
- **Differential Oracle:** `Bitcoin Core v32.1 (in-process static oracle libs)`
- **Combined Cross-ISA Executions:** **3169.01B (3,169,013,261,352)** across **25729** completed slices (**1265.37 fuzz-hours**)
- **Linux x86-64 Executions:** **1776.65B (1,776,647,931,432)** (15000 slices, 728.92 fuzz-hours)
- **macOS Apple Silicon (AArch64) Executions:** **1392.37B (1,392,365,329,920)** (10729 slices, 536.45 fuzz-hours, 0 crashes)
- **In-Process Core v32.1 Script Differential Executions:** **102.82B (102,815,355,170)** (0 mismatches)
- **Active Coverage-Guided Corpus:** **188,266** unique inputs (**12,455** libFuzzer edges)
- **Unresolved Crashes / Mismatches (All Platforms):** **0**
- **LLVM C-Boundary Coverage (`llvm-cov`):** **60.1%** lines (2789/4640), **59.2%** branches (3873/6542), **58.3%** functions
- **Constant-Time Secret-Taint Proof (`valgrind ctgrind` on `secp256k1_point_ct.asm`):** **PASS** (verified `2026-12-15T03:40:20Z`, 0 secret-dependent branches/loads)

### Linux x86-64 Per-Target Cumulative Breakdown

| Target | Surface Under Test | Slices | Total Executions | Avg Rate | Corpus | Edges | Crashes |
|---|---|---:|---:|---:|---:|---:|---:|
| `fuzz_tx_asm` | x86-64 NASM (`bitcoin_tx.asm`) | 881 | 461,777,545,002 | 3.16M/s | 1,217 | 15 | 0 |
| `fuzz_script_asm` | x86-64 NASM (`bitcoin_interp.asm`) | 880 | 109,761,782,672 | 753.0k/s | 10,456 | 63 | 0 |
| `fuzz_cons_asm` | x86-64 NASM (`bitcoin_cons.asm`) | 880 | 527,475,154,327 | 3.62M/s | 814 | 9 | 0 |
| `fuzz_miniscript` | C (`miniscript.c`) + ASan/UBSan | 876 | 5,740,619,747 | 39.5k/s | 43,289 | 3,197 | 0 |
| `fuzz_wallet_addr` | C + asm (`wallet_core.c`, `bech32`) + ASan/UBSan | 877 | 51,813,499,887 | 356.6k/s | 214 | 105 | 0 |
| `fuzz_rpc_json` | C (`rpc_json.c`) + ASan/UBSan | 874 | 4,642,698,161 | 32.1k/s | 27,581 | 865 | 0 |
| `fuzz_script_diff_inproc` | x86-64 NASM vs Bitcoin Core v32.1 (`EvalScript`) | 828 | 102,815,355,170 | 706.2k/s | 9,133 | 120 | 0 |
| `fuzz_tx_diff_core` | x86-64 NASM vs Core v32.1 (`CTransaction`) | 761 | 26,336,089,950 | 191.9k/s | 4,106 | 165 | 0 |
| `fuzz_muhash_diff` | x86-64 NASM vs Core v32.1 (`MuHash3072`) | 760 | 2,970,536,130 | 21.7k/s | 732 | 32 | 0 |
| `fuzz_secp256k1_diff` | x86-64 NASM vs `libsecp256k1.a` | 760 | 1,355,928,002 | 9.9k/s | 3,101 | 56 | 0 |
| `fuzz_bip324_diff` | C + asm vs Core v32.1 (`BIP324Cipher`) | 760 | 1,197,826,413 | 8.7k/s | 1,909 | 208 | 0 |
| `fuzz_bech32_diff` | x86-64 NASM vs Core v32.1 (`bech32`, `CSHA256`) | 760 | 144,820,610,316 | 1.06M/s | 54 | 41 | 0 |
| `fuzz_blockfilter_diff` | C (`block_filter.c`) vs Core v32.1 (`GCSFilter`) | 759 | 23,373,962,104 | 170.8k/s | 29,746 | 120 | 0 |
| `fuzz_p2p_cmpct_asm` | x86-64 NASM (`bitcoin_p2p/cmpct.asm`) | 759 | 297,016,941,237 | 2.17M/s | 1,217 | 26 | 0 |
| `fuzz_cluster_mempool` | C (`mempool_cluster.c`) + ASan/UBSan | 759 | 1,521,804,245 | 11.1k/s | 2,243 | 573 | 0 |
| `fuzz_psbt_descriptor` | C (`descriptor.c`, `psbt_update.c`) + ASan/UBSan | 759 | 3,113,372,131 | 22.8k/s | 31,390 | 4,905 | 0 |
| `fuzz_wallet_coinsel` | C (`wallet_bnb.c`, `wallet_coinsel.c`) + ASan/UBSan | 759 | 162,676,198 | 1.2k/s | 854 | 248 | 0 |
| `fuzz_utxo_lsm_chaos` | C + asm (`bitcoin_utxo_lsm.asm`, `utxo_lsm_mm.c`) | 759 | 487,309,669 | 3.6k/s | 621 | 6 | 0 |
| `fuzz_rpc_http` | Custom target | 183 | 1,668,346,317 | 50.4k/s | 12,893 | 835 | 0 |
| `fuzz_undo_v3` | Custom target | 183 | 8,119,802,868 | 245.1k/s | 6,477 | 371 | 0 |
| `fuzz_wallet_crypter` | Custom target | 183 | 476,070,886 | 14.4k/s | 219 | 495 | 0 |

### macOS Apple Silicon (AArch64) Per-Target Cumulative Breakdown

Native Apple Silicon `Darwin arm64` runner (`com.bmc.fuzz`, updated `2026-12-15T05:49:13Z`, commit `6385388e`):

| Target | Surface Under Test (AArch64) | Slices | Total Executions | Avg Rate | Crashes |
|---|---|---:|---:|---:|---:|
| `fuzz_tx_asm` | AArch64 Mach-O (`port/osx/bitcoin_tx.S`) | 1961 | 588,974,384,384 | 1.67M/s | 0 |
| `fuzz_cons_asm` | AArch64 Mach-O (`port/osx/bitcoin_cons.S`) | 1495 | 419,429,320,192 | 1.56M/s | 0 |
| `fuzz_script_asm` | AArch64 Mach-O (`port/osx/bitcoin_interp.S`) | 1961 | 119,742,353,408 | 339.2k/s | 0 |
| `fuzz_wallet_addr` | C + AArch64 (`wallet_core.c`, `bech32.S`) + ASan/UBSan | 1493 | 93,864,537,344 | 349.3k/s | 0 |
| `fuzz_miniscript` | C (`miniscript.c`) + ASan/UBSan (arm64) | 1495 | 61,169,876,736 | 227.3k/s | 0 |
| `fuzz_rpc_json` | C (`rpc_json.c`) + ASan/UBSan (arm64) | 1492 | 11,574,143,744 | 43.1k/s | 0 |
| `fuzz_rpc_http` | AArch64 target | 276 | 22,848,304,640 | 459.9k/s | 0 |
| `fuzz_undo_v3` | AArch64 target | 278 | 73,677,977,856 | 1.47M/s | 0 |
| `fuzz_wallet_crypter` | AArch64 target | 278 | 1,084,431,616 | 21.7k/s | 0 |
| **Total (macOS ARM64)** | **6 Native Apple Silicon Targets** | **10729** | **1,392,365,329,920** | **721.0k/s** | **0** |

## Defects Caught & Resolved by Fuzzing / Static Auditors

Every crash or static-audit defect discovered by the hardening suite is pinned with a permanent regression seed in `fuzz/gen_seeds.py`:

| Date | Target / Tool | Platform | Defect Found | Resolution |
|---|---|---|---|---|
| 2026-11-28 | `lf_psbt_descriptor` (ASan) | Linux x86-64 (`asm/psbt_update.c`) | Heap-buffer-overflow read (+ `uint64` length wraparound) in `input_spk()` calling legacy unbounded `rd_varint()` on a malformed `witness_utxo` (`0x01`) with a `0xff` CompactSize at the buffer tail (caught within 45 min of live 24/7 fuzzing). | Deleted unbounded `rd_varint()`, switched `input_spk()` to bounded `rd_varint_b()` + overflow-free `sl <= wu->vl - 8 - cc`; pinned exact 74-byte crashing PSBT seed. |
| 2026-11-28 | `valgrind ctgrind` (`ctgrind_secp256k1`) | Linux x86-64 &amp; macOS ARM64 | Secret-dependent branches in `sc_split_lambda` (`cmp/jne` in `asm/secp256k1_scalar.asm`, `cmp/b.ne` in `port/osx/secp256k1_scalar.S`) and `jz .fallback` / `cbz w0, 9f` in `point_scalar_mul_glv_ct` &amp; `point_scalar_mul_glvj_ct` (`secp256k1_point_ct.{asm,S}`) leaked scalar taint into control flow. | Replaced identity comparison with branchless XOR/OR + `(x | -x) >> 63`, added constant-time canonical reduction `sc_add(k, 0)` before GLV split, and removed unreachable fallback branches. Verified `valgrind --error-exitcode=42 fuzz/ctgrind_secp256k1` exits `0` across all 5 CT routines. |
| 2026-11-28 | `fuzz_tx_asm` (guard-paged) | macOS Apple Silicon (ARM64) | `_tx_txid` in `port/osx/bitcoin_tx.S` clobbered cursor `x9` with `#0x02000000` on non-canonical 9-byte `0xff` CompactSize script lengths, causing remote `SIGSEGV` read at `0x02000000 + len`. | Fixed both input &amp; output loops to compare against scratch `x13` (`dbaff5b3`); pinned seed `05_ff_scriptlen_arm64_clobber.bin`. |
| 2026-11-28 | `scripts/arm64_abi_audit.py` | macOS Apple Silicon (ARM64) | Transient 8-byte SP misalignment in `port/osx/bitcoin_tx.S` (`ldr x27, [sp], #8; add sp, sp, #8`). | Replaced with atomic 16-byte aligned `ldr x27, [sp], #16` (`dbaff5b3`); 0 violations across all 50 `.S` files. |

## Methodology & Honest Scope Limits

- **Assembly guard pages & ABI poison (`fuzz/guard_buf.h`, `fuzz/abi_poison.S`):** Every input to `tx_parse`/`tx_txid`, `script_eval`, `cons_verify`, `bech32_*`, `sha256_full`, `ecdsa_verify`, `muhash`, and `p2p`/`cmpct` is wrapped in a hand-authored ABI register-poison trampoline (verifying every callee-saved GPR/SIMD register + x86-64 `DF==0` on every call) and tested flush against both upper and lower `PROT_NONE` guard pages.
- **18-Target `BMC-GAUNTLET` Coverage-Guided Engine & Core `qa-assets`:** Continuous fuzzing runs 6 idle-priority Clang `libFuzzer` workers seeded from Bitcoin Core's public `qa-assets` fuzz corpora (48,000+ inputs across all 18 targets), including **7 in-process Bitcoin Core v31.1 / `libsecp256k1` differential oracles** (`EvalScript`, `CTransaction`, `MuHash3072`, `libsecp256k1`, `BIP324Cipher`, `bech32`/`CSHA256`, `GCSFilter`), stateful cluster-mempool &amp; LSM storage chaos, ASan+UBSan on C boundaries, `llvm-cov` coverage telemetry, Valgrind `ctgrind` constant-time proof, and ARM64 cross-ISA corpus replay.
- **Honest Scope Limits:** Sustained multi-month soak duration is still accruing, live multi-node adversarial P2P network fuzzing over sockets is separate from in-process framing fuzzing, and upstream `bitcoinfuzz` ecosystem registration remains a follow-on milestone.

## Reproducing & Updating This Ledger

```sh
# Replay deterministic seed corpus + short smoke campaign (Linux x86-64 or macOS ARM64)
make -C fuzz replay && make -C fuzz smoke

# Refresh this attestation from a running continuous fuzzing host's fuzz_stats.json
python3 fuzz/record_fuzz_stats.py --stats fuzz/fuzz_stats.json --render-md docs/audits/FUZZING_ATTESTATION.md
```
