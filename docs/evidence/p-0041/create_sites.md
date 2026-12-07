# P-0041 — the residual create failure and why the cached run was shorter

Two instruments were used, both measured:

* the per-create log `RTC_DIAG_CREATE_LOG=1` (one `CREATE …` line per placed/committed create),
* the A/B diff `tools/scratch/create_ab.py` between a run with `RTC_SLOT85_HEAP_CACHE=0` (pid 23652)
  and one with `=1` (pid 26776).

The DR trace of the cold sites (§1.2 of the spec) was **not needed**: the CREATE log answered the
question directly and the assert count went to 0 with the fix (see P-0042), so there is no residual
create left to trace at `0x1edbfdd` / `0x5b04092`. Recorded honestly rather than run for form.

## §1.1 — the two create sites (offline, `tools/disasm.py`)

| site | what it is |
|---|---|
| `IMG+0x5b04073` -> `0x6ebaa0` -> `0x6eb740` at `0x5b04092` | descriptor-range create; result stored in `IMG+0x84062f8`; **no NULL check** before the range builder |
| `IMG+0x1edbfd8` -> `0x6ebaa0` -> `0x6eb740` at `0x1edc007` | structurally identical; result stored in `IMG+0x8d59bd8`; the range size comes from `(count*stride + 31) >> 5` |

Both consume the wrapper's return as a pointer (store + pass to the range builder), so a 0 return IS a
failure for both — it is not a void/BOOL method. The `0xffffffff00000001` seen in the DR trace is the
**argument** the caller builds (`movabs 0xffffffff00000000` + low bit), i.e. the console "unbound
descriptor" payload, not a return value.

## §1.3 — the A/B, and the mechanism (MEASURED)

    off: placed_ok=7 committed_ok=30 placed_failed=30     (pid 23652)
    on : placed_ok=1 committed_ok=11 placed_failed=12     (pid 26776)

The cache run is shorter because it dies earlier, not because creates fail more often: with the cache
the assert moved from site 1 (`0x5b04097`, six events in the baseline) to site 2 (`0x1edc00c`) and
became unhandled (`UEF reached … exit 0x80000003`).

The decisive pair of lines (same call, same desc, same offset):

    OFF n=13 heap=0x1f8dea9e3c0 heap_size=0x89700000 heap_flags=0x421 offset=0xe770000
             dim=1 width=0x70800 flags=0x14 hr=0x0
    ON  n=13 heap=0x2a44b059d50 heap_size=0x400000   heap_flags=0x84  offset=0xe770000
             dim=1 width=0x70800 flags=0x4  hr=0x80070057

The pointer the cache handed out was **not the heap we stored**: `GetDesc` under it reported a 4 MiB
heap with buffer-only flags (`0x84`), i.e. D3D12Core had recycled the object. `heap_flags` feeds
`translate_resource_flags`, so the resource desc lost `ALLOW_CROSS_ADAPTER` (`0x14` -> `0x4`) and the
placement was rejected with `E_INVALIDARG`.

Cause: the per-call path releases the heap (`release_com(heap)`) after a create, which was harmless
when every call opened its own heap. With a shared cached heap that release dropped the **cache's**
only reference: call #2 opened (refs=1) + AddRef for the cache (2) -> release (1); call #3 used it and
released (0); call #4 read a freed object and crashed (`rip=create_placed_resource_x+0xefb`,
`read target=0x40`, `rcx` = the cached pointer whose memory was zeroed).

Control (offline, `tools/scratch/addr_heap_probe.rs` §G): AddRef/Release on a PC heap behaves normally
(`addref -> refs=2`, `release -> refs=1`, `GetDesc` still valid), and opening the same base twice
returns two distinct objects. So the refcount is trustworthy; the bug was our own release.

## Verdict

* (a) the residual `0x6eb888` under the cache was the **stale cached heap** (use-after-release), not a
  create-shape problem;
* (b) the run was shorter because the assert moved to the second site and became unhandled;
* (c) the second site is a real consumer of the create result (fails when the create fails), so it is
  not a "void returns 0" false alarm.
