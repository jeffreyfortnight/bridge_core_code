# C4 — post-fatal hang: module classification

## Instrumentation (cold path, MEASURED build)

`dump_hang_threads` in the launcher now takes a `TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32`
snapshot of the TARGET process and resolves each thread's Win32 start address against that module
list (`name +rva`). The previous `GetModuleHandleExW` call resolved against the launcher's own
modules, which is why 74 of 89 lines in `hang-30288.log` said `module=?`. The new path runs only
when the 55 s launcher timeout fires, before the hard kill. `verify.ps1` ALL PASS
(`verify.log`).

### Layout defect found and fixed before any runtime use

The first version of `ModuleEntry32` declared `sz_module: [u16; 257]` and asserted 1088 bytes.
`tlhelp32.h` (SDK 10.0.22621.0) declares `WCHAR szModule[MAX_MODULE_NAME32 + 1]` with
`MAX_MODULE_NAME32 = 255`, i.e. 256 wchars; the x64 struct is 1080 bytes
(48 header + 512 + 520). `Module32FirstW` validates `dwSize`, so the wrong size would have failed
the snapshot and silently produced `module=?` for every thread again — a fix that looks right and
does nothing. Corrected to 1080.

Proof is a runtime test, not an assertion: `tests::module_snapshot_names_the_current_process`
calls `target_modules(GetCurrentProcessId())` and requires a non-empty list that contains the
current executable module. MEASURED: `cargo test -p rtc-launcher` -> 1 passed (`verify.log`).

The dump header now records `modules=<n>`, so an empty snapshot is visible instead of being hidden
behind 89 unresolved lines.

No hang has occurred since this change, so the new format has no post-fatal runtime evidence yet.

## Existing dump classified statically (MEASURED)

Image base `0x7ff6c7880000`, `SizeOfImage=0xb06d000` (PE header, read-only). Of the 89 threads in
`hang-30288.log`: 46 start inside the title image (`IMG +rva`), 15 in known system modules
(ntdll/ucrtbase/msvcrt/shcore/windhawk), 28 outside the title image with unresolved module names.

The fatal tid 11640 starts at `IMG+0x2215eca`/`0x2215ea0`, a generic title worker thunk. The proxy
can create threads (`objwrap.rs` fence mirror poller; DIAG DR workers), but this dump cannot prove
whether any of the 28 unresolved addresses belongs to one: no target module snapshot was recorded
in that run.

**Verdict: UNKNOWN, instrumented.** The old hypothesis "audio-bridge worker or frame-clock wait"
is not supported by the start address. No A/B fix is claimed, and no hardware setting was touched.
Full classification: `hang_classification.txt`.
