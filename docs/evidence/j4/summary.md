# J4 — captured D3D12Core C++ throws decoded offline (no new launch)

Method (MEASURED): `python tools/throw_report.py` over the already-captured
`typed.log` of `j3-exec{1..5}` and `j2-reswrap-on{1..5}` (10 runs, all
`RTC_DIAG_CPP_THROW=1` production stack, wall `IMG+0x2474606`, reason
`0x887a0001`). Full output: `throw-report.txt` in this directory. No title
launch was made and no runtime instrument was added.

## Corrections to the starting premise (measured in these logs)

- Not 32 throws per run: 1452–1464 `CPPTHROW code=` lines per run. Six VEH
  handlers (one per proxy module: gfx_extra, alloc_shim, gfx_x, audio_x,
  apu_x, chad_x) each log the same physical throw, so the physical count is
  bounded by [max per-owner count, total] = [253–260, 1452–1464] per run
  (exact dedupe is impossible: `_com_error` objects are reused). The old
  STATUS line "32x `0xE06D7363` throws per run" is superseded by this.
- `obj_plus8` is the full u64 at object+8; low32 is the HRESULT, high32 is
  the next field (e.g. `0x19880070057`, `0x7ffe887a0005`). All grouping below
  is by low32.
- `CPPTHROW` lines carry no `t_ms`; ordering vs `DEVREMOVED` is by file
  position only. Sublines of concurrent throws interleave, so type/module/bt
  are aggregated as counters; candidate stacks use nearest-line attribution
  (consistent across all six owners and all 10 files).
- Every decoded throw type is the same: `type0=".?AV_com_error@@"`
  (14571/14571 info lines, zero UNKNOWN, zero `.?AV…Exception` types).
  Throw modules: `D3D12Core.dll` 14012 lines, `d3d12.dll` 515 lines.

## Table (10 files, code-line counts)

| HRESULT (low32) | meaning | code lines | IN_INIT=yes |
|---|---|---:|---:|
| `0x80070057` | E_INVALIDARG | 12995 | 360 (36/file) |
| `0x8007000e` | E_OUTOFMEMORY | 1391 | 0 |
| `0x887a0005` | DXGI_ERROR_DEVICE_REMOVED | 180 (18/file) | 0 |
| `0x887a0001` | DXGI_ERROR_INVALID_CALL (the removal reason) | **0** | 0 |

Throws start at line ~4254 of every log, well before `E1K firsttick`
(line ~15100), and the device survives the `0x80070057`/`0x8007000e` stream
for the full ~21–24 s to the wall. Those throws are raised and caught inside
D3D12Core/d3d12 (typical stack ends
`… D3D12Core+0x7783 <- +0xd896c <- d3d12+0x2fc3a <- IMG+0x247fe6d <- …`);
the only proxy frame in each bt is the observing VEH handler itself.

## The only DXGI-family throws: `0x887a0005` is a symptom, not the cause

Exactly 18 code lines (3 physical bursts × 6 owners) per file, on the thread
that later hits the abort. Timing vs the `DEVREMOVED` observation line:

- `j3-exec{2,3}`: all 18 strictly **after** `DEVREMOVED`; the last earlier
  throw of any kind is ~16.5k lines before it. The wall and reason are
  identical with zero preceding `0x887a0005` throws.
- the other 8 files: the bursts straddle the observation — first
  `0x887a0005` throw 39–127 lines before `DEVREMOVED`, the rest after.

`DEVREMOVED` is logged when the title reaches the abort trap and calls
`GetDeviceRemovedReason`, i.e. it timestamps the *observation* of the loss,
not the loss itself. A `_com_error(0x887a0005)` thrown by D3D12Core (stack
`… +0x83b46 <- +0x82224 <- +0x5f227 <- d3d12+0x34b35 <- IMG+0x6dd8b <- …`)
after the device is already removed is the expected internal behaviour, and
`0x887a0005` ≠ the recorded reason `0x887a0001` in any case: a DEVICE_REMOVED
throw cannot be the INVALID_CALL that removed the device.

## IN_INIT

`IN_INIT=yes` is exactly 36 code lines per file, all `0x80070057` — the
separate one-shot-init category (P-0032), not device-loss related.

## Verdict

- **Branch A (a captured throw is the invalid call that removed the
  device): REFUTED.** No captured throw in 10 runs carries `0x887A0001`;
  the only DXGI-family throw (`0x887A0005`) is a post-loss symptom (in
  2/10 runs it occurs only after the loss was already observed, wall
  unchanged). No fix is designed from the throws.
- **Branch C (SEH shield for unwind through Rust frames): NOT supported.**
  The backtraces show the throw raised and caught inside
  D3D12Core/d3d12; no proxy/Rust frame sits between throw site and catch.
- The `0x80070057`/`0x8007000e` stream is **not the removal reason**
  (HRESULT mismatch, present from before firsttick, device survives ~21 s);
  what D3D12Core rejects-and-recovers there remains a detail-level unknown,
  not an E1k lead.
- Next lead remains **Branch B prerequisite**: measure the console slot
  `0x23` (`ExecuteCommandLists2X`) token/flags contract (GDKX header +
  logged argument values) before any translation is attempted; the other
  candidate is an async GPU fault outside every wrapped call. Neither is
  measured yet — no gate ships from J4.
