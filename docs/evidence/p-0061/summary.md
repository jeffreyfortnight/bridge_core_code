# P-0061 — slot 86 named; `IMG+0x5707b8c` causal hypothesis REFUTED

Truth labels: MEASURED = command ran here / header read here; REPORTED = external spec;
HYPOTHESIS = falsifiable but unproven; UNKNOWN = not established.

## 1. Device slot map (MEASURED, static)

Commands: `python tools/table_map.py --check 0x56`, `--check 0x39`; direct read of vendored
`gdkx/Microsoft GDK__261000__xbox__include__gen9__d3d12_xs.h` lines 22354–22383, 23477–23600.

- `D3D12Device_Function_Table` + 7 base entries = **83 slots (0..82)**; this is what P-0040
  measured and what the proxy name table still covers.
- `D3D12Device1_Function_Table` adds 83 `CreatePipelineLibrary`, 84
  `SetEventOnMultipleFenceCompletion`, 85 `SetResidencyPriority`.
- `D3D12Device2_Function_Table` adds **86 (0x56, byte offset 0x2b0) `CreatePipelineState`**
  with signature `(pDevice, const D3D12_PIPELINE_STATE_STREAM_DESC*, REFIID, void** ppPipelineState)`.
- 56 (0x38) is `SerializeGraphicsPipelineStateX`, 57 (0x39) is
  `DeserializeGraphicsPipelineStateX`, 60 (0x3c) is `CreateGraphicsPipelineStateX`.

Therefore the old SKILL/STATUS line "`0x56` = UNKNOWN; Serialize is a possible label" is
**WRONG** and is corrected. The older P-0040 statement remains true for the *83-entry base
table only*: slot 86 is beyond it, but it is named by the Device2 extension of the same trusted
header. `tools/table_map.py` still reports `table_len=83` because it deliberately parses only the
base table.

The proxy's `high_slot_hit` currently answers slot 86 with `E_NOTIMPL` and does not write
`*out`; DIAG measured `hr=0x80004001 out=0x0` with `out_arg=r9` (pid 15484, excerpt in
`docs/evidence/p-0061-diag/diag_excerpts.txt`).

## 2. What `IMG+0x5707b8c` actually is (MEASURED, image READ ONLY)

Artifacts: `fn_5707ad0.txt`, `fn_cc2520.txt`, `fn_1d962a0.txt`, `fn_cc38a0_head.txt`,
`fn_5204e60.txt`, `fn_34beb0.txt`, `fn_501f330.txt` (all in this directory, produced by
`python tools/disasm.py <image> <rva>`). Function bounds from `.pdata`:
`IMG+0x5707ad0..0x5707b91`, `IMG+0xcc2520..0xcc2678`, `IMG+0x1d962a0..0x1d962fb`,
`IMG+0x34beb0..0x34c146`.

- `IMG+0x5707b38`: `test rax,rax; je IMG+0x5707b8c; int3`. The call is
  `IMG+0x5707b33 -> IMG+0x5204e60` (a `jmp`) `-> IMG+0x34beb0`.
  This is a **failed create**, not an empty hash lookup. `IMG+0x34beb0` allocates/initialises
  a title object (`IMG+0x501f390`, `IMG+0x501f330`) and returns it in `rax`, or returns 0.
- `rsi` at the trap is the second argument of `IMG+0x5707ad0`. It is used only to read
  `rbx=[rsi+8]`; it is not a hash key passed to the create call.
- Back through `IMG+0xcc2520` (line `0xcc266e`) and `IMG+0x1d962a0`, `rsi` comes from the
  third argument of `IMG+0x1d962a0`; at `IMG+0xcc397a` that argument is the **previous
  value of the global `IMG+0x84dcbf0`** (`mov r8, [rip+...]`, line `0xcc394e`). After a
  successful create the result is stored back to the same global at `0xcc3990`.
- A targeted RIP-relative scan of `.text` found 24 references to the five globals
  `0x84dcbf0/0x84dcbf8/0x84dcc00/0x84dcc08/0x84dcc10`. They are read/written by title code
  at `0xcc394e..0xcc3a93`, initialised at `0x5c42b44/0x5c42b4b`, and cleared at `0x328f854..0x328f929`.
  **No device create out-parameter writes them.** So `rsi=0` is the title's own empty
  global slot, not a PSO handle returned by our layer.
- `rcx` at the trap is the first argument passed to `IMG+0x34beb0`; it is forwarded as `rdx`
  to `IMG+0x501f330`, which stores it as a tagged pointer at `object+0x30`. The first words
  `{0xff, 0x2d8}` are consistent with a tag/key object, but the spec's "256 buckets / 728
  entries hash map" reading is **UNPROVEN here** and is not adopted.

## 3. Runtime correlation attempt (MEASURED, DIAG default OFF)

`RTC_DIAG_PSO_CREATE=1` was added as a lock-free ring (atomics only in the hot path; the
VEH prints once at the target int3). `tools/verify.ps1` -> ALL PASS
(`docs/evidence/p-0061/verify.log`).

| pid | flags | endpoint | note |
|---|---|---|---|
| 15484 | `xg-full+mixed+cmdlist-console+diag-pso-create`, per-call logging | `IMG+0x344196` | 82 723 `PSO slot=` lines moved the wall; DIAG timing perturbed, not a verdict |
| 27388 | same, ring buffer | `IMG+0xf2cc4b` | did not reach `0x5707b8c`; no `PSO DIAG assert` line |
| 17308 | control, no `diag-pso-create` | `IMG+0x344196` | control also did not reach `0x5707b8c` this session |

Preserved P-0059 run pid 9932 (which DID reach the wall, `docs/evidence/p-0061/p0059_wall_window.txt`):

- 54 832 `DEV slot=0x56` calls; the last before the wall is line 166417
  (`rcx=0x199bcc9f900 rdx=0x46128ff940 r9=0x46128ff968`).
- The wall thread is tid 13672 with `rsp=0x46122fe1c0` (BREAKCTX line 166523): a **different
  stack region** (`0x46128...` vs `0x46122...`). Therefore "slot 86 returned NULL immediately
  before the assert on the same thread" is not true in the only preserved reproduction.
- `BREAKCTX`: `rax=0`, `rsi=0`, `rcx=0x18c80002a90`, matching the static failed-create path.

## 4. Verdict

- `slot 86 = CreatePipelineState` — **MEASURED** (header + proxy DIAG).
- The P-0061 hypothesis "we fail slot 86 -> NULL handle -> title key 0 -> `0x5707b8c`" —
  **REFUTED**: the trap is a failed title-side object create whose key is the title's own
  global; that global is never a device out-parameter, and the last slot-86 calls in the
  preserved wall log belong to another thread. No same-run causality was obtained because
  this session's DIAG and control runs moved to older intermittent walls.
- The cause of `IMG+0x5707b8c` stays **UNKNOWN**. Per `AGENTS.md` §5 a fix must not be
  written without a verdict, so P-0062's container was **not** implemented in this commit.
- `RTC_DIAG_PSO_CREATE` stays default OFF and is not in the production stack.

## 5. Commands

```text
python tools/table_map.py --check 0x56
python tools/table_map.py --check 0x39
python tools/disasm.py <image> 0x5707ad0 --count 120
python tools/disasm.py <image> 0xcc2520 --count 140
python tools/disasm.py <image> 0x34beb0 --count 160
tools/verify.ps1 -> ALL PASS
tools/scratch/bounded_run.ps1 -Tag p-0061-diag -XgFull -XgMixed -CmdListLayout -DiagPsoCreate
tools/scratch/bounded_run.ps1 -Tag p-0061-control -XgFull -XgMixed -CmdListLayout
```
