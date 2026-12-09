# HISTORY — one line per closed wall

Format: `<wall> -> <cause> -> <fix> — measured: <artifact>`. One physical line per wall, so
`grep '^P-'` is the ledger. Steps that closed no wall (infrastructure, refuted hypotheses) are an
index at the bottom: narrative lives in git log and `docs/evidence/`. The pre-reconstruction
`P-0000` snapshot is REPORTED (the old `bridge_core` mirror, its own P-numbering), not re-measured.

P-0027: `rip=0` (NULL descriptor-heap real vtable slot) -> `heap_get_gpu_handle` forwarded to a NULL real slot 12 -> NULLSLOT guard + vt_audit + /MAP symbolizer — measured: resolve_rva 0x33080 -> `heapwrap::heap_get_gpu_handle+0x10`; verify ALL PASS; new wall `0x555e3b1`.
P-0028: `0x555e3b1` write 0x1 -> heap CPU/GPU getters forwarded to the wrong real slots (11/12 instead of 9/10, rdx out-param) -> forward to 9/10 with `rdx=&out` — measured: GetCPU=0x267d5350000, GetGPU=0x5678a01000000; `555e3b1` and `rip=0` gone; verify ALL PASS.
P-0032: `0x1d52fa1` audio one-shot init re-entry assert -> our slot 0x85 passed console layouts 0x3/0x6 to PC `CreatePlacedResource` (E_INVALIDARG for 30/30 textures) and the init left its latch set -> create always in COMMON + unplaceable textures to the committed pool + throw decode + `RTC_DIAG_APU_ONESHOT` — measured: `1d52fa1` 6 -> 0 in 5/5 runs, 30/30 committed hr=0x0; verify ALL PASS; new wall `0xf2cc4b`.
P-0034: `0xf2cc4b` (assert after `XMemMapPhysicalPagesScatter` returns FALSE) -> a zero-page clear left the page MEM_FREE and the last page of a large placeholder cannot be split -> release with `MEM_RELEASE|MEM_PRESERVE_PLACEHOLDER`, rebuild a one-page placeholder, roll the batch back — measured: `f2cc4b` 6 -> 0 in 5/5 runs, 11/11 scatters ret=1; verify ALL PASS; new wall `0x6eb888`.
P-0042: `0x6eb888` (descriptor slot allocator says "no slot") -> our create returned NULL: 38 multi-GB heaps hit E_OUTOFMEMORY, and the cache handed out a RECYCLED heap because the per-call release dropped the cache's only reference -> one AddRef per cached heap + `from_cache` guard — measured: 8/8 runs `6eb888` 6 -> 0, 3 heaps/run, placed 7 -> 9, committed 30/30; verify ALL PASS.
P-0045: sentinel execute `0xffffffff00000001` -> the title called slot 10 of our 9-slot `XGTextureAddressComputer` (out-of-bounds table) -> 14-slot table from the GDKX header + `GetResourceTiling` with all out-parameters — measured: sentinel execute 0 in 5/5; `6eb888`/`1d52fa1`/`555e3b1`/`f2cc4b` 0, placed 9; verify ALL PASS; new wall `0x51fbd71`.
P-0051: `0x51fbd71` int3 -> `IMG+0x3441f0` rejects NumStandardMips >= 7; we put all 9 mips there with NumPackedMips=0 -> header-correct packed-mip split (standard=1/packed=8) + mixed page arrays per element — measured: hash 0 in 5/5, placed 24-63, committed 48-66, scatter 31-32; verify ALL PASS; new endpoints `0x344196` (3/5) and `0x56b69` (2/5) recorded, not skipped.
P-0054: `0x344196` int3 -> slot 25 returned size=0xffffffffffffffff align=0 for GDKX format 118 (`D16_UNORM_S8_UINT`), missing from the texel table -> factual GDKX bytes for formats 113/114 and 116..120, 189..191 — measured: 7 -> 0 in 5/5; free commit 39.2 -> 38.7 GiB; verify ALL PASS.
P-0059: `0x56b69` -> our 0x38-byte `ObjWrap` has no console inline state, so the title's 16-byte records hit our own magic at +0x18 -> return the `d3d12_xs.h` List object with put/limits = 0 (all commands out of line) — measured: 0 in 7/7 runs; guards `1d52fa1/555e3b1/f2cc4b/6eb888` 0; verify ALL PASS; new wall `0x5707b8c`.
B3: `0xabfe1b` (slot 108 PC poison `u64::MAX`) -> the title checks the high dword of SizeInBytes -> layer allocation model instead of forwarding the poison (`RTC_ALLOC2_NO_POISON`) — measured: 5 ON runs `abfe1b=0` (docs/evidence/b3); new wall `0x14a6390`.
B4: `0x5707b8c` (slot 133 refused a MEM_RESERVE VA, then the PC heap open refused protect=0x0) -> the console reserves VA and maps pages later -> `RTC_SLOT85_RESERVED_OK` + one 64 KiB `RTC_SLOT85_RESERVE_COMMIT` window — measured: all ON runs `5707b8c=0` (docs/evidence/b4); new wall `0x14a6390`.
C2: `0x14a6390` (PC refuses a committed 3D texture) -> DS|UAV conflict plus illegal committed state 0x8 -> drop UAV only on DS resources and legalize state 0x8 -> 0x10 (`RTC_SLOT85_DEPTH_UAV_XLAT`) — measured: ON 5/5 wall=0, OFF 4/5 reproduces; verify ALL PASS (docs/evidence/c2).
D4a: fresh-region `0x5707b8c` heap-open failure -> the PC API opens only a WHOLE committed allocation, so a fresh reserved region still fails the heap open -> committed texture on the failure path (`RTC_SLOT85_HEAP_FALLBACK`) — measured: 5/5 ON `5707b8c=0`, OFF reproduces it 3/5; verify ALL PASS; promoted; W-fatal `0x2474606` remains open.

## Index: steps that closed no wall (evidence + git log carry the narrative)

Infrastructure: A1 (E1k made measurable: t_ms on firsttick/VEH/UEF, launcher T0/TARGET, runner survival/e1k — a1), A2 (superseded DXIL capture removed — a2), A3 (dead files removed — a3), A4 (device table parsed to 139 slots — table_map --check 0x85), C3/C5 (B3/B4/C2 gates promoted to production defaults; 64 KiB windows counted as `reserve_windows` — c2).
P-0000: flat snapshot would not build -> crate layout reconstructed (75 files) — REPORTED (pre-reconstruction).
P-0029/P-0030/P-0031: audio worker model refuted (the title never calls XApuEnqueueCommand; the assert is a thread-local one-shot init guard) — docs/evidence/p-0031.
P-0033: page-number invariant + commit preflight (PAGENUM unaligned 0; DStorage/D3D12 descs locked field for field) — docs/evidence/p-0033.
P-0035/P-0036: descriptor-heap ABI named; "the console heap base is the placement address" refuted — docs/evidence/p-0035, p-0036.
P-0037/P-0040: commit returns ~5 s after exit ("held until reboot" was a sampling artifact; the launcher waits 8 s) — docs/evidence/p-0037, p-0040.
P-0038: descriptor wall named (NULL create result, 38 multi-GB heaps) — docs/evidence/p-0038.
P-0039: cached heap fixed the budget but not the wall (placed 7 -> 1) — docs/evidence/p-0039.
P-0049: historical scatter failures NOT reproduced (0/20) — docs/evidence/p-0049.
P-0061: `0x5707b8c` is a failed-create assert, not a hash lookup; the presumed PSO causality is refuted — docs/evidence/p-0061.
B0/B1/B2: failed-create chain named (slots 133/127/108, no PSO slot); the per-thread ring ends with slot 0x6c `u64::MAX`; the post-fatal hang is dumped, cause UNKNOWN — docs/evidence/b0..b2.
C1: a local controlled PC probe named the 3D-texture invalid fields (sanity S_OK) — docs/evidence/c1.
C4: post-fatal hang threads classified against the TARGET module snapshot (46 title / 15 system / 28 unresolved), cause UNKNOWN — docs/evidence/c4.
J2: V-DIRECT hole measured; fake resource objects crash the PC core, a real-object vtable hook names direct `ID3D12Resource::Map` `hr=0x80070057` on the D4a committed-fallback textures before the loss (3/3 OFF, 5/5 ON, guards unchanged), causal link to `0x887a0001` UNKNOWN — docs/evidence/j2/summary.md.
R1-foundation: TOML subset `core/config.cpp` and SPSC `core/log.cpp` with a shutdown path; `BRIDGE_ENABLE_AVX2` option (CI OFF), MSVC env set without `reg.exe`; 14 C++ unit tests and verify ALL PASS with AVX2 ON and OFF — docs/evidence/r1/verify2.log, avx2-off.log (gate 3/3 C++ launcher runs still open).
J3a: no forwarded PC `ExecuteCommandLists` before device loss -> refuted J2-log `recent_gpu` premise and added a dedicated N=64 monotonic exec ring because the 16-slot shared ring can evict EXEC -> negative verdict: `execs:[(empty)]` in 5/5 bounded runs, no submit to name, §1.3 sync gate not added; endpoint/guards unchanged — measured: docs/evidence/j3/summary.md, verify-exec-ring.log.
