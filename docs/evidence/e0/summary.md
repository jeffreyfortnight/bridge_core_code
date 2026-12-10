# E0 — offline audit (no launches, 2026-12-10)

Two questions that the owner's plan asked to settle from already-captured data, before spending
machine time. Both answers are MEASURED from committed artifacts; neither required a run.

## E0a — slot-133 placement offsets vs the requested alignment

Source: `docs/evidence/s0-baseline/typed-extract.txt` (32 `ALIGNMIS` lines) and
`docs/evidence/j9h-taln{1,2}` (the `RTC_DEV_TEX_ALIGN=1` A/B).

- 32 of 226 placements per run land at a heap offset that is **not** a multiple of the resource's
  allocation alignment (`align=0x10000`): offsets `% 0x10000` spread over all twelve 4 KiB residues
  (0x1000..0xf000), so this is ordinary 4 KiB granularity, not a single systematic slip.
- The heap base itself is 64 KiB aligned, so `va % align == off % align` for every row — the VA
  inherits the misalignment. Dimensions: 26 x `dim=3` (TEXTURE2D), 6 x `dim=4` (TEXTURE3D).
- With `RTC_DEV_TEX_ALIGN=1` the mismatches disappear (0 `ALIGNMIS` in both A/B runs) and the wall
  stays `IMG+0x2474606` (survival 22.0/22.2 s). **Verdict: a misaligned placement offset is not the
  remover.** The rounding A/B engaged (0 hits), so this is a real A/B, not a silent no-op.
- Residual, UNKNOWN and NOT a device-loss lead: the per-call HRESULT of the unaligned creates cannot
  be read from the committed extracts (`DEV slot=0x85 … hr=` is a trace line and the extract filter
  drops it; the raw `typed.log` is gone by policy). The aggregate census counts them as successes.
  A wrong offset would mis-place tiles — a P1b picture-quality item, not this wall.

## E0b — the watchdog stall cannot be classified from the existing hang dumps

Source: `docs/evidence/j9h-hrdrB/hang-6484.log` (96 threads, the watchdog endpoint
`IMG+0x2215c35`), `docs/evidence/s0-baseline/hang-23092.log`, plus the C4 classification in
`docs/evidence/c4/`.

- The launcher's hang dump records **thread start addresses only** — `HANG tid=… start=… module=…
  +0x…`. There is no RIP and no stack in the file, so the dump cannot say what any thread is
  waiting on.
- Resolving the start addresses against the target image (`tools/disasm.py`):
  - ~30 title threads start at `IMG+0x2215ea0`, which is the MSVC `std::thread` invoke trampoline
    (`mov rdx, gs:[0x58]`; store `[rcx+0x10]` to `[tls+0x410]`; `call qword ptr [rsi]`) — a thread
    factory, not a wait site.
  - the main thread starts at `IMG+0x56a1ec8`, a CRT entry thunk (`sub rsp,0x28`; call
    `IMG+0x56a1edc`, the `__security_cookie` init; tail `jmp`), i.e. the process entry, not a wait.
- **Verdict: H-WD (the main loop stands on an unsignalled frame fence) is NOT confirmed and NOT
  refuted by this evidence — the instrument is blind to it.** The honest next instrument is a
  stack-walking hang dump in the launcher (cold, fires only on the hang timeout, walks each thread's
  stack and prints `IMG+off` frames). Until that exists, any statement about "which fence the title
  waits on" is a guess and must not be written into STATUS as measured.
