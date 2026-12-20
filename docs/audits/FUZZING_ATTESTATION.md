# Continuous Adversarial Fuzzing Attestation

Dated, evidence-backed ledger of continuous assembly-native and C adversarial fuzzing
for Bitcoin Machine Code (`bmc`), complementing [`docs/PARITY_ATTESTATION.md`](../PARITY_ATTESTATION.md).

## Latest Cumulative Snapshot

- **Updated (UTC):** `2026-12-20T06:00:30Z`
- **Campaign Start (UTC):** `2026-11-28T06:43:09Z`
- **Commit Verified:** `45c117f3` (`v0.9.0`)
- **Primary Runner (Linux x86-64):** `Linux x86_64` (`bmc-fuzz.service`, idle-priority `Nice=19`, `IOSchedulingClass=idle`)
- **Secondary Runner (macOS ARM64):** `Darwin arm64` (`com.bmc.fuzz` LaunchAgent, idle-priority `Nice=19`, native Apple Silicon AArch64 + ASan/UBSan, updated `2026-12-16T03:21:28Z` at commit `45c117f3`)
- **Fuzzing Engine:** `Clang libFuzzer (coverage-guided) + Core qa-assets + PROT_NONE + ABI Poison`
- **Differential Oracle:** `Bitcoin Core v32.1 (in-process static oracle libs)`
- **Combined Cross-ISA Executions:** **3529.26B (3,529,259,543,830)** across **28518** completed slices (**1405.49 fuzz-hours**)
- **Linux x86-64 Executions:** **2028.53B (2,028,531,746,582)** (17360 slices, 847.59 fuzz-hours)
- **macOS Apple Silicon (AArch64) Executions:** **1500.73B (1,500,727,797,248)** (11158 slices, 557.90 fuzz-hours, 0 crashes)
- **In-Process Core v32.1 Script Differential Executions:** **116.63B (116,629,896,077)** (0 mismatches)
- **Active Coverage-Guided Corpus:** **194,754** unique inputs (**12,522** libFuzzer edges)
- **Unresolved Crashes / Mismatches (All Platforms):** **0**
- **LLVM C-Boundary Coverage (`llvm-cov`):** **60.1%** lines (2789/4640), **59.2%** branches (3873/6542), **58.3%** functions
- **Constant-Time Secret-Taint Proof (`valgrind ctgrind` on `secp256k1_point_ct.asm`):** **PASS** (verified `2026-12-20T04:05:49Z`, 0 secret-dependent branches/loads)

### Linux x86-64 Per-Target Cumulative Breakdown

| Target | Surface Under Test | Slices | Total Executions | Avg Rate | Corpus | Edges | Crashes |
|---|---|---:|---:|---:|---:|---:|---:|
| `fuzz_tx_asm` | x86-64 NASM (`bitcoin_tx.asm`) | 994 | 527,099,361,736 | 3.17M/s | 1,217 | 15 | 0 |
| `fuzz_script_asm` | x86-64 NASM (`bitcoin_interp.asm`) | 993 | 110,494,718,560 | 664.7k/s | 10,521 | 63 | 0 |
| `fuzz_cons_asm` | x86-64 NASM (`bitcoin_cons.asm`) | 992 | 604,022,937,312 | 3.64M/s | 814 | 9 | 0 |
| `fuzz_miniscript` | C (`miniscript.c`) + ASan/UBSan | 989 | 6,010,824,369 | 36.3k/s | 44,854 | 3,197 | 0 |
| `fuzz_wallet_addr` | C + asm (`wallet_core.c`, `bech32`) + ASan/UBSan | 990 | 59,161,084,407 | 356.9k/s | 214 | 105 | 0 |
| `fuzz_rpc_json` | C (`rpc_json.c`) + ASan/UBSan | 987 | 5,267,681,135 | 31.9k/s | 28,136 | 865 | 0 |
| `fuzz_script_diff_inproc` | x86-64 NASM vs Bitcoin Core v32.1 (`EvalScript`) | 941 | 116,629,896,077 | 702.4k/s | 9,133 | 120 | 0 |
| `fuzz_tx_diff_core` | x86-64 NASM vs Core v32.1 (`CTransaction`) | 874 | 30,717,440,698 | 194.8k/s | 4,114 | 165 | 0 |
| `fuzz_muhash_diff` | x86-64 NASM vs Core v32.1 (`MuHash3072`) | 873 | 3,443,773,019 | 21.9k/s | 732 | 32 | 0 |
| `fuzz_secp256k1_diff` | x86-64 NASM vs `libsecp256k1.a` | 873 | 1,571,895,478 | 10.0k/s | 3,101 | 56 | 0 |
| `fuzz_bip324_diff` | C + asm vs Core v32.1 (`BIP324Cipher`) | 873 | 1,389,634,548 | 8.8k/s | 1,909 | 208 | 0 |
| `fuzz_bech32_diff` | x86-64 NASM vs Core v32.1 (`bech32`, `CSHA256`) | 873 | 167,969,009,836 | 1.07M/s | 54 | 41 | 0 |
| `fuzz_blockfilter_diff` | C (`block_filter.c`) vs Core v32.1 (`GCSFilter`) | 872 | 27,123,712,863 | 172.4k/s | 31,724 | 120 | 0 |
| `fuzz_p2p_cmpct_asm` | x86-64 NASM (`bitcoin_p2p/cmpct.asm`) | 872 | 344,322,827,406 | 2.19M/s | 1,217 | 26 | 0 |
| `fuzz_cluster_mempool` | C (`mempool_cluster.c`) + ASan/UBSan | 872 | 1,767,066,791 | 11.2k/s | 2,262 | 573 | 0 |
| `fuzz_psbt_descriptor` | C (`descriptor.c`, `psbt_update.c`) + ASan/UBSan | 872 | 3,606,830,648 | 23.0k/s | 32,163 | 4,905 | 0 |
| `fuzz_wallet_coinsel` | C (`wallet_bnb.c`, `wallet_coinsel.c`) + ASan/UBSan | 872 | 188,951,525 | 1.2k/s | 857 | 248 | 0 |
| `fuzz_utxo_lsm_chaos` | C + asm (`bitcoin_utxo_lsm.asm`, `utxo_lsm_mm.c`) | 869 | 547,327,594 | 3.5k/s | 621 | 6 | 0 |
| `fuzz_rpc_http` | Custom target | 293 | 2,862,128,674 | 54.0k/s | 13,913 | 835 | 0 |
| `fuzz_undo_v3` | Custom target | 293 | 13,538,831,539 | 255.2k/s | 6,965 | 371 | 0 |
| `fuzz_wallet_crypter` | Custom target | 293 | 795,812,367 | 15.0k/s | 233 | 562 | 0 |

### macOS Apple Silicon (AArch64) Per-Target Cumulative Breakdown

Native Apple Silicon `Darwin arm64` runner (`com.bmc.fuzz`, updated `2026-12-16T03:21:28Z`, commit `45c117f3`):

| Target | Surface Under Test (AArch64) | Slices | Total Executions | Avg Rate | Crashes |
|---|---|---:|---:|---:|---:|
| `fuzz_tx_asm` | AArch64 Mach-O (`port/osx/bitcoin_tx.S`) | 2008 | 618,540,173,568 | 1.71M/s | 0 |
| `fuzz_cons_asm` | AArch64 Mach-O (`port/osx/bitcoin_cons.S`) | 1543 | 449,385,523,968 | 1.62M/s | 0 |
| `fuzz_script_asm` | AArch64 Mach-O (`port/osx/bitcoin_interp.S`) | 2008 | 125,806,301,184 | 348.1k/s | 0 |
| `fuzz_wallet_addr` | C + AArch64 (`wallet_core.c`, `bech32.S`) + ASan/UBSan | 1541 | 100,390,469,888 | 361.9k/s | 0 |
| `fuzz_miniscript` | C (`miniscript.c`) + ASan/UBSan (arm64) | 1543 | 64,919,541,248 | 233.7k/s | 0 |
| `fuzz_rpc_json` | C (`rpc_json.c`) + ASan/UBSan (arm64) | 1540 | 12,373,555,712 | 44.6k/s | 0 |
| `fuzz_rpc_http` | AArch64 target | 323 | 30,110,797,568 | 517.9k/s | 0 |
| `fuzz_undo_v3` | AArch64 target | 326 | 97,767,451,648 | 1.67M/s | 0 |
| `fuzz_wallet_crypter` | AArch64 target | 326 | 1,433,982,464 | 24.4k/s | 0 |
| **Total (macOS ARM64)** | **6 Native Apple Silicon Targets** | **11158** | **1,500,727,797,248** | **747.2k/s** | **0** |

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
- **21-Target `BMC-GAUNTLET` Coverage-Guided Engine & Core `qa-assets`:** Continuous fuzzing runs idle-priority Clang `libFuzzer` workers seeded from Bitcoin Core's public `qa-assets` fuzz corpora (48,000+ inputs across all 21 Linux targets + 9 macOS ARM64 targets), including **7 in-process Bitcoin Core v32.1 / `libsecp256k1` differential oracles** (`EvalScript`, `CTransaction`, `MuHash3072`, `libsecp256k1`, `BIP324Cipher`, `bech32`/`CSHA256`, `GCSFilter`), custody AEAD/undo/RPC-HTTP harnesses, stateful cluster-mempool &amp; LSM storage chaos, ASan+UBSan on C boundaries, `llvm-cov` coverage telemetry, Valgrind `ctgrind_secp256k1` + `ctgrind_custody` constant-time proofs, and ARM64 cross-ISA corpus replay.
- **Honest Scope Limits:** Sustained multi-month soak duration is still accruing, live multi-node adversarial P2P network fuzzing over sockets is separate from in-process framing fuzzing, and upstream `bitcoinfuzz` ecosystem registration remains a follow-on milestone.

## Reproducing & Updating This Ledger

```sh
# Replay deterministic seed corpus + short smoke campaign (Linux x86-64 or macOS ARM64)
make -C fuzz replay && make -C fuzz smoke

# Refresh this attestation from a running continuous fuzzing host's fuzz_stats.json
python3 fuzz/record_fuzz_stats.py --stats fuzz/fuzz_stats.json --render-md docs/audits/FUZZING_ATTESTATION.md
```
