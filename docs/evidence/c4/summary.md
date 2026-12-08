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

### Second defect, found by the first runtime dump

The `d0-safety` run (pid 11176) hung after the fatal and produced the first dump with the new code:
`HANG dump pid=11176 threads=89 modules=154` — the snapshot works and every thread is classified.
But the names came back double-decoded (`慧敭獟慣汲瑥彴慭瑳牥攮數` for `game_scarlett_master.exe`):
the extern had bound to the **ANSI** `Module32First`/`Module32Next` entry points, so ANSI bytes were
read as UTF-16. Fixed with explicit `#[link_name = "Module32FirstW"/"Module32NextW"]`. The unit test
now also requires the launcher's own module name to end in `.exe` and to be ASCII, which fails on the
ANSI binding. MEASURED: `cargo test -p rtc-launcher` -> 1 passed.

No hang has occurred since the W fix, so the corrected names have no post-fatal dump yet.

## Existing dump classified statically (MEASURED)

Image base `0x7ff6c7880000`, `SizeOfImage=0xb06d000` (PE header, read-only). Of the 89 threads in
`hang-30288.log`: 46 start inside the title image (`IMG +rva`), 15 in known system modules
(ntdll/ucrtbase/msvcrt/shcore/windhawk), 28 outside the title image with unresolved module names.

The fatal tid 11640 starts at `IMG+0x2215eca`/`0x2215ea0`, a generic title worker thunk. The proxy
can create threads (`objwrap.rs` fence mirror poller; DIAG DR workers), but this dump cannot prove
whether any of the 28 unresolved addresses belongs to one: no target module snapshot was recorded
in that run.

## First runtime classification (MEASURED, d0-safety pid 11176)

The first dump made by the new snapshot (`docs/evidence/d0-safety/hang-11176.log`) classified all
89 threads: `modules=154`, zero `module=?`. Because of the ANSI bug above the names needed decoding;
`hang_classification_d0.txt` holds the recovered table:

- 46 `game_scarlett_master.exe` (title), 10 `nvwgf2umx.dll`, 8 `ntdll.dll`, 8 `gameinputredist.dll`,
  4 `ucrtbase.dll`, 4 `Bink2Scarlett.dll`, 2 `combase.dll`, and one each of `windhawk.dll`,
  `CRYPT32.dll`, `inputhost.dll`, `shcore.dll`, `msvcrt.dll`.
- **Two threads start in OUR modules**: tid 16448 in `rtc_layer.dll +0x2a450`, tid 20112 in
  `d3d12_xs.dll +0x570f0`.

**Verdict: our threads are alive after the fatal — the hang is not purely title threads.** They are
candidates for the non-exit, not yet proof: the dump has no stacks. Both addresses are Rust
`std::thread` entry thunks (TEB via `gs:[0x58]`, closure refcount). The only matching spawn sites in
this repository are:

- `rtc_layer.dll +0x2a450` — `rtc-log-writer` (`framelog.rs:122`, `writer_loop`), started by
  `framelog::init` on layer init.
- `d3d12_xs.dll +0x570f0` — `mirror_poller` (`objwrap.rs:657`), started on the first fence with a
  mirror. The other two proxy spawns (`rtc-descalloc`, `rtc-hash`) are DIAG-only and stay unarmed
  without their env flags.

Neither thread is joined by the title, and a live Rust thread alone does not keep a process alive;
so this names the candidates, it does not prove the cause. No fix is claimed here and no hardware
setting was touched. Full static classification of the old dump: `hang_classification.txt`; runtime
one: `hang_classification_d0.txt`.
