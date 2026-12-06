# HISTORY — one line per closed wall

Format: `P-xxxx: wall -> cause -> fix — measured: <command> -> <artifact>`.

P-0000: flat snapshot would not build -> files flattened, no crate layout -> reconstructed rtc/ + proxy/
  workspaces (75 files) — measured: tools/verify.ps1 -> ALL PASS (rtc 6/6, proxy 300/300, check OK).

Prior walls P-0001..P-0062 are REPORTED (carried in the snapshot's embedded status, not re-measured
here). They are listed in the code comments and will be re-verified as each is touched.