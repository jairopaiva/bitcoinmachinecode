# Continuous Adversarial Fuzzing Attestation

Dated, evidence-backed ledger of continuous assembly-native and C adversarial fuzzing
for Bitcoin Machine Code (`bmc`), complementing [`docs/PARITY_ATTESTATION.md`](../PARITY_ATTESTATION.md).

## Latest Cumulative Snapshot

- **Updated (UTC):** `2026-12-06T20:47:49Z`
- **Campaign Start (UTC):** `2026-11-28T06:43:09Z`
- **Commit Verified:** `6385388e` (`v0.9.0`)
- **Primary Runner (Linux x86-64):** `Linux x86_64` (`bmc-fuzz.service`, `6 workers`, `Nice=19`, `IOSchedulingClass=idle`)
- **Secondary Runner (macOS ARM64):** `Darwin arm64` (`com.bmc.fuzz` LaunchAgent, `6 workers`, `Nice=19`, native Apple Silicon AArch64 + ASan/UBSan, updated `2026-12-06T21:25:23Z` at commit `6385388e`)
- **Fuzzing Engine:** `Clang libFuzzer (coverage-guided) + Core qa-assets + PROT_NONE + ABI Poison`
- **Differential Oracle:** `Bitcoin Core v32.1 (in-process static oracle libs)`
- **Combined Cross-ISA Executions:** **3120.34B (3,120,341,049,209)** across **25457** completed slices (**1251.73 fuzz-hours**)
- **Linux x86-64 Executions:** **1759.50B (1,759,499,721,849)** (14849 slices, 721.32 fuzz-hours)
- **macOS Apple Silicon (AArch64) Executions:** **1360.84B (1,360,841,327,360)** (10608 slices, 530.40 fuzz-hours, 0 crashes)
- **In-Process Core v32.1 Script Differential Executions:** **101.84B (101,835,028,538)** (0 mismatches)
- **Active Coverage-Guided Corpus:** **187,767** unique inputs (**12,455** libFuzzer edges)
- **Unresolved Crashes / Mismatches (All Platforms):** **0**
- **LLVM C-Boundary Coverage (`llvm-cov`):** **60.1%** lines (2789/4640), **59.2%** branches (3874/6542), **58.3%** functions
- **Constant-Time Secret-Taint Proof (`valgrind ctgrind` on `secp256k1_point_ct.asm`):** **PASS** (verified `2026-12-06T19:06:00Z`, 0 secret-dependent branches/loads)

### Linux x86-64 Per-Target Cumulative Breakdown

| Target | Surface Under Test | Slices | Total Executions | Avg Rate | Corpus | Edges | Crashes |
|---|---|---:|---:|---:|---:|---:|---:|
| `fuzz_tx_asm` | x86-64 NASM (`bitcoin_tx.asm`) | 873 | 457,117,405,133 | 3.16M/s | 1,217 | 15 | 0 |
| `fuzz_script_asm` | x86-64 NASM (`bitcoin_interp.asm`) | 872 | 109,709,631,301 | 760.1k/s | 10,441 | 63 | 0 |
| `fuzz_cons_asm` | x86-64 NASM (`bitcoin_cons.asm`) | 872 | 521,983,716,677 | 3.62M/s | 814 | 9 | 0 |
| `fuzz_miniscript` | C (`miniscript.c`) + ASan/UBSan | 869 | 5,723,632,463 | 39.7k/s | 43,167 | 3,197 | 0 |
| `fuzz_wallet_addr` | C + asm (`wallet_core.c`, `bech32`) + ASan/UBSan | 870 | 51,355,472,437 | 356.5k/s | 214 | 105 | 0 |
| `fuzz_rpc_json` | C (`rpc_json.c`) + ASan/UBSan | 867 | 4,604,095,153 | 32.1k/s | 27,547 | 865 | 0 |
| `fuzz_script_diff_inproc` | x86-64 NASM vs Bitcoin Core v32.1 (`EvalScript`) | 820 | 101,835,028,538 | 706.5k/s | 9,133 | 120 | 0 |
| `fuzz_tx_diff_core` | x86-64 NASM vs Core v32.1 (`CTransaction`) | 754 | 26,063,124,977 | 191.7k/s | 4,105 | 165 | 0 |
| `fuzz_muhash_diff` | x86-64 NASM vs Core v32.1 (`MuHash3072`) | 753 | 2,941,250,049 | 21.7k/s | 732 | 32 | 0 |
| `fuzz_secp256k1_diff` | x86-64 NASM vs `libsecp256k1.a` | 753 | 1,343,480,653 | 9.9k/s | 3,101 | 56 | 0 |
| `fuzz_bip324_diff` | C + asm vs Core v32.1 (`BIP324Cipher`) | 753 | 1,185,868,218 | 8.7k/s | 1,909 | 208 | 0 |
| `fuzz_bech32_diff` | x86-64 NASM vs Core v32.1 (`bech32`, `CSHA256`) | 753 | 143,367,697,011 | 1.06M/s | 54 | 41 | 0 |
| `fuzz_blockfilter_diff` | C (`block_filter.c`) vs Core v32.1 (`GCSFilter`) | 752 | 23,140,162,510 | 170.6k/s | 29,613 | 120 | 0 |
| `fuzz_p2p_cmpct_asm` | x86-64 NASM (`bitcoin_p2p/cmpct.asm`) | 752 | 294,075,452,201 | 2.17M/s | 1,217 | 26 | 0 |
| `fuzz_cluster_mempool` | C (`mempool_cluster.c`) + ASan/UBSan | 752 | 1,507,263,987 | 11.1k/s | 2,242 | 573 | 0 |
| `fuzz_psbt_descriptor` | C (`descriptor.c`, `psbt_update.c`) + ASan/UBSan | 752 | 3,083,024,368 | 22.8k/s | 31,352 | 4,905 | 0 |
| `fuzz_wallet_coinsel` | C (`wallet_bnb.c`, `wallet_coinsel.c`) + ASan/UBSan | 752 | 161,035,003 | 1.2k/s | 854 | 248 | 0 |
| `fuzz_utxo_lsm_chaos` | C + asm (`bitcoin_utxo_lsm.asm`, `utxo_lsm_mm.c`) | 752 | 483,621,185 | 3.6k/s | 621 | 6 | 0 |
| `fuzz_rpc_http` | Custom target | 176 | 1,587,436,589 | 49.8k/s | 12,793 | 835 | 0 |
| `fuzz_undo_v3` | Custom target | 176 | 7,775,129,875 | 244.0k/s | 6,422 | 371 | 0 |
| `fuzz_wallet_crypter` | Custom target | 176 | 456,193,521 | 14.3k/s | 219 | 495 | 0 |

### macOS Apple Silicon (AArch64) Per-Target Cumulative Breakdown

Native Apple Silicon `Darwin arm64` runner (`com.bmc.fuzz`, updated `2026-12-06T21:25:23Z`, commit `6385388e`):

| Target | Surface Under Test (AArch64) | Slices | Total Executions | Avg Rate | Crashes |
|---|---|---:|---:|---:|---:|
| `fuzz_tx_asm` | AArch64 Mach-O (`port/osx/bitcoin_tx.S`) | 1946 | 579,082,212,608 | 1.65M/s | 0 |
| `fuzz_cons_asm` | AArch64 Mach-O (`port/osx/bitcoin_cons.S`) | 1482 | 411,282,846,720 | 1.54M/s | 0 |
| `fuzz_script_asm` | AArch64 Mach-O (`port/osx/bitcoin_interp.S`) | 1946 | 117,759,346,176 | 336.2k/s | 0 |
| `fuzz_wallet_addr` | C + AArch64 (`wallet_core.c`, `bech32.S`) + ASan/UBSan | 1480 | 92,018,917,888 | 345.4k/s | 0 |
| `fuzz_miniscript` | C (`miniscript.c`) + ASan/UBSan (arm64) | 1482 | 60,144,201,472 | 225.5k/s | 0 |
| `fuzz_rpc_json` | C (`rpc_json.c`) + ASan/UBSan (arm64) | 1479 | 11,353,583,872 | 42.6k/s | 0 |
| `fuzz_rpc_http` | AArch64 target | 263 | 20,826,525,696 | 439.9k/s | 0 |
| `fuzz_undo_v3` | AArch64 target | 265 | 67,382,000,128 | 1.41M/s | 0 |
| `fuzz_wallet_crypter` | AArch64 target | 265 | 991,692,800 | 20.8k/s | 0 |
| **Total (macOS ARM64)** | **6 Native Apple Silicon Targets** | **10608** | **1,360,841,327,360** | **712.7k/s** | **0** |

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
