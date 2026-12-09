# B2 (J4 Branch B) — console slot 0x23 contract measured; PC translation REFUTED 5/5

Phase 1 — contract measurement (MEASURED, run `b1-ecl2x-measure`, endpoint
unchanged: wall `IMG+0x2474606`, placed=226, committed=474, all guards 0).
Dedicated 0x23 handler with `RTC_DIAG_ECL2X_ARGS=1` logged the arguments of
every call (552 captured lines in `ecl2x-args.txt`, glued-line losses from
concurrent appends aside). ABI from GDKX `d3d12_xs.h` (MEASURED):
`ExecuteCommandLists2X(this, Count:u32, ppCommandLists,
Token:u64 /*D3D12XBOX_FRAME_PIPELINE_TOKEN*/, Flags:u32
/*D3D12XBOX_EXECUTE_COMMAND_LIST_FLAGS*/)` returning void; header slot
counting also identifies queue `0x1f`=CopyPageMappingsBatchX,
`0x20`=PresentX, `0x22`=Signal2X, `0x23`=ExecuteCommandLists2X.

Measured values over the run:

| field | values |
|---|---|
| count | 1 (277 calls), 2 (271 calls) — never 0 |
| flags | 0x0 (276), 0x3 (272) = NO_SWITCH_BUFFER\|CHAIN_SEGMENTS |
| token | monotonic 1 → 276, repeated in pairs (one flags=0 submit, one flags=0x3 submit per token) |

Phase 2 — gated translation A/B (MEASURED, this binary, sequential bounded
runs). ON = `RTC_DEV_ECL2X=1`: unwrap lists to real PC lists, PC
`ExecuteCommandLists` (slot 10), then signal a cached PC fence with the
console token (queue Signal slot 14); flags logged, bits outside {1,2}
rejected honestly.

| run | wall | placed | committed | guard 1d52fa1 | survival_ms |
|---|---|---:|---:|---:|---:|
| off1..3 (3/3) | IMG+0x2474606 | 226 | 473 | 0 | 19141–20563 |
| on1..5 (5/5) | IMG+0x1d52fa1 | 3 | 25–26 | 7 | 922–3094 |

Verdict: the translation revives the closed `IMG+0x1d52fa1` guard and
collapses placement to 3 in 5/5 ON runs — an exact reproduction of the
refuted D4b plain submit, now with the token/flags contract measured and
emulated. Branch B is therefore REFUTED as an E1k cause-fix: the breakage
is the PC execution of console-recorded list contents (P1b-class), not the
token/flags handling. Per the D4b discipline (SKILL.md), the gate code, the
`RTC_DEV_ECL2X`/`RTC_DIAG_ECL2X_ARGS` flags and the runner switches are
deleted in the same step; the dedicated 0x23 handler is removed and slot
0x23 returns to the generic high-slot path. Nothing ships.
