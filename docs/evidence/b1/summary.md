# B1 — static name of the `IMG+0x34beb0` create chain and its device dependency

Image: `C:\unreal_project\jeff_alpha_project\game_scarlett_master.exe` (READ ONLY). Tool: `tools/disasm.py`.
Device slot names: `tools/table_map.py` (139-slot cumulative table, A4).

## Verdict: **V-B** — the chain depends on RESOURCE contracts, not on PSO

`IMG+0x34beb0` builds a **resource** wrapper, not a pipeline. Its sub-create `IMG+0x193de10` calls only
`CreatePlacedResourceX1` (slot 133, `+0x428`) and `CreateCommittedResource3` (slot 127, `+0x3f8`); the
helper it calls, `IMG+0xabfad0`, calls only `GetResourceAllocationInfo2` (slot 108, `+0x360`).
**No PSO slot is called anywhere in the chain**: no `+0x2b0` (86 `CreatePipelineState`), no `+0x1c8` (57),
no `+0x1f0` (62), no `+0x50`/`+0x58` (10/11). MEASURED by grepping every `call qword ptr [reg+off]` in
`fn_193de10.txt` and `fn_abfad0.txt`.

The leading hypothesis of the brief (slot 86 returns `E_NOTIMPL` -> no pipeline object -> assert) is
therefore **REFUTED** for both endpoints. B3 as written (console PSO container for slot 86) must NOT be
implemented; it would add an object nobody in this chain asks for.

## The two endpoints, with the measured cause

Both are one log line before the wall, in every run (excerpts in `window_<pid>_<wall>.txt`):

| Endpoint | Runs | Last typed line before the wall | Cause |
|---|---|---|---|
| `IMG+0x5707b8c` | 4/4 (11348, 30484, 4328, 23324) | `DEV slot=0x85 … VirtualQuery got=48 state=0x2000 … -> E_INVALIDARG` | slot 133 refuses a VA inside a **MEM_RESERVE** region |
| `IMG+0xabfe1b` | 3/3 (14128, 9168, 29824) | `DEV slot=0x6c alloc2 pc … -> size=0xffffffffffffffff align=0x10000` | slot 108 forwards the PC poison `SizeInBytes = u64::MAX` |

`state=0x2000` is `MEM_RESERVE` (Windows `MEM_COMMIT`=0x1000, `MEM_RESERVE`=0x2000, `MEM_FREE`=0x10000).
Our handler requires `MEM_COMMIT`; the console title reserves a large VA and places resources inside it,
which is the normal Xbox model (reserve now, map physical pages later — the layer already handles
`XMemMapPhysicalPages`).

## Disassembly facts (MEASURED, `fn_*.txt`)

- `IMG+0x34beb0`: `call IMG+0x2478140` (descriptor predicate) -> false returns 0 immediately
  (`0x34bed6 -> 0x34c0c8: xor esi,esi`). Then either the reuse path (`rsi != 0`) or the create path
  (`0x34bf88`: `IMG+0x501f390` alloc, `IMG+0x501f330` init), then `call IMG+0x193de10` at `0x34bffc`;
  `test al,al; je 0x34c0c0` releases the object and returns 0. Two more asserts in the same function:
  `int3` at `0x34c0bd` when `IMG+0x501f530` fails, and the caller's `int3` at `0x5707b8c`.
- `IMG+0x2478140`: a pure predicate over the descriptor (words `+0`, `+2`, byte `+7` = format, `+0xb`,
  `+0xc`, `+0xd`). It does **not** touch the device: the "pipeline exists" reading is wrong.
- `IMG+0x193de10`: reads `word [rcx+0xe]`, calls slot 133 twice (`0x193dff8`, `0x193e2d4`) and slot 127
  (`0x193e1b4`); on a negative HRESULT from slot 133 it hits `int3` at `0x193e00f` (an endpoint never
  observed), on `IMG+0xabfad0` failure it returns false.
- `IMG+0xabfad0`: calls slot 108, copies the 16-byte answer, requires `Alignment == 0x1000` (else one
  retry), then `cmp dword [rsi+4], 0` — the high dword of `SizeInBytes` must be zero — else `int3` at
  `0xabfe1b`. This is the same contract P-0054 fixed for slot 25 (`GetResourceAllocationInfo`), on the
  Device8 extension slot.
- `IMG+0x501f390` / `IMG+0x501f330` / `IMG+0x501f530`: pooled-object alloc / init (tag at `+0x30`,
  refcount at `+0x38`) / final step. Not device-facing.

## What this means for B3

The fix is two contract translations, both gated and default OFF (A/B keeps the old behaviour):

1. slot 133: accept a VA whose region is `MEM_RESERVE` (the offset math only needs `allocation_base`).
2. slot 108: never forward a poisoned allocation info; fall back to the layer's own model and log it.

Both are exactly the class of fix the project allows (ABI translation, no assert skip, no fake S_OK).
Whether the next honest failure appears after fix 1 (heap open over a reserved base) is UNKNOWN and is
what the first ON run will say.
