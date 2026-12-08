# B2 — per-thread create-family ring: the wall thread itself calls slot 0x6c

Instrumentation: `RTC_DIAG_PSO_THREAD=1` (DIAG, default OFF) keeps a thread-local ring of the last 8
create-family device calls — `{10, 11, 25, 57, 62, 67, 86}` (pipeline family, per the brief) plus
`{108, 127, 133}` (resource family, because B1 named those). One TLS store per call, no file I/O;
dumped ONCE from the VEH when an `int3` lands on `IMG+0x5707b8c`, `0xabfe1b`, `0x34c0bd` or
`0x193e00f`.

## Result (MEASURED, same run, same thread)

`pso_thread_wall_30676.txt` (wall `IMG+0xabfe1b`, wall tid 23964):

    [5/8] slot=0x85 hr=0x0        out=0x236ad6ef4d0
    [6/8] slot=0x85 hr=0x0        out=0x24215cdfde0
    [7/8] slot=0x85 hr=0x0        out=0x24215cde2b0
    [8/8] slot=0x6c hr=PENDING    out=0xffffffffffffffff   <- immediately before the int3

`pso_thread_wall_17264.txt` (wall `IMG+0xabfe1b`, wall tid 31512) shows the identical tail:
`[8/8] slot=0x6c hr=PENDING out=0xffffffffffffffff`.

`hr=PENDING` is honest: `GetResourceAllocationInfo2` returns its 16-byte struct through the SRET
convention, so the HRESULT sits in EAX and is not reachable from Rust — the recorded VALUE is the
answer, and `0xffffffffffffffff` is the PC poison that the assert at `IMG+0xabfe1b` tests
(`cmp dword [size+4], 0`).

## Verdict

**Same-thread causality for endpoint `IMG+0xabfe1b` is CONFIRMED**: the thread that hits the int3 is
the thread whose last create-family call is slot 108 `GetResourceAllocationInfo2`, and that call
returned `SizeInBytes = u64::MAX`. P-0061 could not settle this with a global ring; the per-thread
ring does.

Slot 86 is **absent from the ring in both runs** — no `CreatePipelineState` call precedes the wall on
the wall thread, which independently confirms B1's static verdict (V-B: resource contracts, not PSO).

Endpoint `IMG+0x5707b8c` was not captured with the ring (2/2 diag runs took the `0xabfe1b` branch).
Its same-run evidence stays the log adjacency of B1 (4/4 runs: the line immediately before the wall
is slot 133 refusing a `MEM_RESERVE` VA). A third diag run would be needed to also prove it
per-thread; it is not required to name the cause, which is already measured.
