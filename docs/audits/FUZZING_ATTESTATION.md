# Continuous Adversarial Fuzzing Attestation

Dated, evidence-backed ledger of continuous assembly-native and C adversarial fuzzing
for Bitcoin Machine Code (`bmc`), complementing [`docs/PARITY_ATTESTATION.md`](../PARITY_ATTESTATION.md).

## Latest Cumulative Snapshot

- **Updated (UTC):** `2026-12-15T14:02:03Z`
- **Campaign Start (UTC):** `2026-11-28T06:43:09Z`
- **Commit Verified:** `6385388e` (`v0.9.0`)
- **Primary Runner (Linux x86-64):** `Linux x86_64` (`bmc-fuzz.service`, idle-priority `Nice=19`, `IOSchedulingClass=idle`)
- **Secondary Runner (macOS ARM64):** `Darwin arm64` (`com.bmc.fuzz` LaunchAgent, idle-priority `Nice=19`, native Apple Silicon AArch64 + ASan/UBSan, updated `2026-12-15T14:00:22Z` at commit `9a348b77`)
- **Fuzzing Engine:** `Clang libFuzzer (coverage-guided) + Core qa-assets + PROT_NONE + ABI Poison`
- **Differential Oracle:** `Bitcoin Core v32.1 (in-process static oracle libs)`
- **Combined Cross-ISA Executions:** **3223.91B (3,223,910,375,134)** across **26052** completed slices (**1281.56 fuzz-hours**)
- **Linux x86-64 Executions:** **1793.15B (1,793,148,810,718)** (15160 slices, 736.96 fuzz-hours)
- **macOS Apple Silicon (AArch64) Executions:** **1430.76B (1,430,761,564,416)** (10892 slices, 544.60 fuzz-hours, 0 crashes)
- **In-Process Core v32.1 Script Differential Executions:** **103.67B (103,672,432,948)** (0 mismatches)
- **Active Coverage-Guided Corpus:** **188,788** unique inputs (**12,455** libFuzzer edges)
- **Unresolved Crashes / Mismatches (All Platforms):** **0**
- **LLVM C-Boundary Coverage (`llvm-cov`):** **60.1%** lines (2789/4640), **59.2%** branches (3873/6542), **58.3%** functions
- **Constant-Time Secret-Taint Proof (`valgrind ctgrind` on `secp256k1_point_ct.asm`):** **PASS** (verified `2026-12-15T08:57:15Z`, 0 secret-dependent branches/loads)

### Linux x86-64 Per-Target Cumulative Breakdown

| Target | Surface Under Test | Slices | Total Executions | Avg Rate | Corpus | Edges | Crashes |
|---|---|---:|---:|---:|---:|---:|---:|
| `fuzz_tx_asm` | x86-64 NASM (`bitcoin_tx.asm`) | 888 | 465,837,672,738 | 3.16M/s | 1,217 | 15 | 0 |
| `fuzz_script_asm` | x86-64 NASM (`bitcoin_interp.asm`) | 887 | 109,807,262,511 | 746.8k/s | 10,460 | 63 | 0 |
| `fuzz_cons_asm` | x86-64 NASM (`bitcoin_cons.asm`) | 887 | 532,276,257,942 | 3.62M/s | 814 | 9 | 0 |
| `fuzz_miniscript` | C (`miniscript.c`) + ASan/UBSan | 884 | 5,759,940,739 | 39.2k/s | 43,418 | 3,197 | 0 |
| `fuzz_wallet_addr` | C + asm (`wallet_core.c`, `bech32`) + ASan/UBSan | 885 | 52,333,452,317 | 356.6k/s | 214 | 105 | 0 |
| `fuzz_rpc_json` | C (`rpc_json.c`) + ASan/UBSan | 882 | 4,687,306,784 | 32.0k/s | 27,615 | 865 | 0 |
| `fuzz_script_diff_inproc` | x86-64 NASM vs Bitcoin Core v32.1 (`EvalScript`) | 835 | 103,672,432,948 | 705.9k/s | 9,133 | 120 | 0 |
| `fuzz_tx_diff_core` | x86-64 NASM vs Core v32.1 (`CTransaction`) | 769 | 26,645,293,736 | 192.1k/s | 4,106 | 165 | 0 |
| `fuzz_muhash_diff` | x86-64 NASM vs Core v32.1 (`MuHash3072`) | 768 | 3,004,285,779 | 21.7k/s | 732 | 32 | 0 |
| `fuzz_secp256k1_diff` | x86-64 NASM vs `libsecp256k1.a` | 768 | 1,370,246,143 | 9.9k/s | 3,101 | 56 | 0 |
| `fuzz_bip324_diff` | C + asm vs Core v32.1 (`BIP324Cipher`) | 768 | 1,211,487,193 | 8.7k/s | 1,909 | 208 | 0 |
| `fuzz_bech32_diff` | x86-64 NASM vs Core v32.1 (`bech32`, `CSHA256`) | 768 | 146,468,591,331 | 1.06M/s | 54 | 41 | 0 |
| `fuzz_blockfilter_diff` | C (`block_filter.c`) vs Core v32.1 (`GCSFilter`) | 767 | 23,644,082,863 | 170.9k/s | 29,887 | 120 | 0 |
| `fuzz_p2p_cmpct_asm` | x86-64 NASM (`bitcoin_p2p/cmpct.asm`) | 767 | 300,381,147,711 | 2.17M/s | 1,217 | 26 | 0 |
| `fuzz_cluster_mempool` | C (`mempool_cluster.c`) + ASan/UBSan | 767 | 1,539,131,740 | 11.1k/s | 2,245 | 573 | 0 |
| `fuzz_psbt_descriptor` | C (`descriptor.c`, `psbt_update.c`) + ASan/UBSan | 767 | 3,148,401,055 | 22.8k/s | 31,452 | 4,905 | 0 |
| `fuzz_wallet_coinsel` | C (`wallet_bnb.c`, `wallet_coinsel.c`) + ASan/UBSan | 767 | 164,540,103 | 1.2k/s | 854 | 248 | 0 |
| `fuzz_utxo_lsm_chaos` | C + asm (`bitcoin_utxo_lsm.asm`, `utxo_lsm_mm.c`) | 766 | 491,115,908 | 3.6k/s | 621 | 6 | 0 |
| `fuzz_rpc_http` | Custom target | 190 | 1,747,763,513 | 50.8k/s | 12,980 | 835 | 0 |
| `fuzz_undo_v3` | Custom target | 190 | 8,463,049,293 | 246.0k/s | 6,540 | 371 | 0 |
| `fuzz_wallet_crypter` | Custom target | 190 | 495,348,371 | 14.4k/s | 219 | 495 | 0 |

### macOS Apple Silicon (AArch64) Per-Target Cumulative Breakdown

Native Apple Silicon `Darwin arm64` runner (`com.bmc.fuzz`, updated `2026-12-15T14:00:22Z`, commit `9a348b77`):

| Target | Surface Under Test (AArch64) | Slices | Total Executions | Avg Rate | Crashes |
|---|---|---:|---:|---:|---:|
| `fuzz_tx_asm` | AArch64 Mach-O (`port/osx/bitcoin_tx.S`) | 1979 | 599,231,887,872 | 1.68M/s | 0 |
| `fuzz_cons_asm` | AArch64 Mach-O (`port/osx/bitcoin_cons.S`) | 1514 | 430,432,960,256 | 1.58M/s | 0 |
| `fuzz_script_asm` | AArch64 Mach-O (`port/osx/bitcoin_interp.S`) | 1979 | 121,854,556,928 | 342.1k/s | 0 |
| `fuzz_wallet_addr` | C + AArch64 (`wallet_core.c`, `bech32.S`) + ASan/UBSan | 1511 | 96,202,118,400 | 353.7k/s | 0 |
| `fuzz_miniscript` | C (`miniscript.c`) + ASan/UBSan (arm64) | 1513 | 62,501,034,752 | 229.5k/s | 0 |
| `fuzz_rpc_json` | C (`rpc_json.c`) + ASan/UBSan (arm64) | 1510 | 11,859,067,904 | 43.6k/s | 0 |
| `fuzz_rpc_http` | AArch64 target | 294 | 25,403,123,712 | 480.0k/s | 0 |
| `fuzz_undo_v3` | AArch64 target | 296 | 82,072,344,832 | 1.54M/s | 0 |
| `fuzz_wallet_crypter` | AArch64 target | 296 | 1,204,469,760 | 22.6k/s | 0 |
| **Total (macOS ARM64)** | **6 Native Apple Silicon Targets** | **10892** | **1,430,761,564,416** | **729.8k/s** | **0** |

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
