# Measurement protocol (AGENTS.md §1, SKILL.md §3): ONE bounded launch, preflight + hard timeout +
# cooldown. The defaults and the stack below must match docs/STATUS.md "Reproduction".
# Default stack = the measured best production stack (P-0051/54/59 fixes ON).
# A/B controls: -LegacyXg -NoMixed -NoAllocExact -NoCmdList reproduce older paths.
param(
  [string]$Tag = "run",
  [switch]$LegacyXg,        # RTC_XG_COMPUTER=tiling instead of full
  [switch]$NoMixed,         # RTC_XMEM_SCATTER_MIXED=0
  [switch]$NoAllocExact,    # RTC_ALLOC_INFO_FORMAT_EXACT=0
  [switch]$NoCmdList,       # RTC_DEV_CMDLIST_LAYOUT=0 (old 0x38 wrapper)
  [switch]$Slot25Trace,
  [switch]$DiagPsoCreate,
  [switch]$DiagPsoThread,
  [switch]$DiagDrainCtx,   # E2/E3/F2: cold read-only deferred-release context (DIAG-cold)
  [switch]$DiagFenceTrace, # F2: log only -1 writes into our fence mirror (DIAG-cold)
  [switch]$DiagVerifyCtx,  # G2: one-shot cold DR0 capture at IMG+0x4fb0e24 (DIAG-cold)
  [switch]$DiagDevWatch,   # H2: cold device-loss watchdog + GPU ring (DIAG-cold)
  [switch]$DiagPcRing,     # J1: atomics-only ring of last 1024 PC calls, dumped at DEVLOST/wall
  [switch]$DiagResWrap,    # J2: wrap ID3D12Resource/ID3D12Heap outs, fail ring dumped at DEVLOST/wall
  [switch]$DiagTrace,      # per-call typed trace (DIAG-hot; default OFF = production stack)
  [switch]$DiagDred,       # J5: DRED breadcrumbs/page-fault dump at DEVLOST (pair with -DiagDevWatch)
  [switch]$ObjFree,        # S10 A/B: free wrapper boxes on final Release (default OFF)
  [switch]$MarkRet,        # J9f: RTC_MARK_SKIP_ASSERT=2 (return without marking tail)
  [switch]$DiagMarkDr,     # J9g: RTC_DIAG_MARK_DR=1 (one-shot DR0 at checker-A epilogue)
  [switch]$ViewSkip,       # J9g: RTC_DEV_VIEW_SKIP=1 (do not forward RTV/DSV creates)
  [switch]$NullSrvSkip,    # J9g: RTC_DEV_NULLSRV_SKIP=1 (do not forward null-resource SRVs)
  [switch]$BufSrv0Skip,    # J9h: RTC_DEV_BUFSRV0_SKIP=1 (do not forward NumElements=0 buffer SRVs)
  [switch]$PlacedClearDrop,# J9h: RTC_DEV_PLACED_CLEAR_DROP=1 (no clear value on placed creates)
  [switch]$Mark133Skip,    # J9h: RTC_DEV_MARK133_SKIP=1 (refuse checker-A epilogue placements)
  [switch]$NoDepthSrv,     # J9h: RTC_DEV_DEPTH_SRV=0 (verbatim depth SRVs, A/B control)
  [switch]$TexAlign,       # J9h: RTC_DEV_TEX_ALIGN=1 (round texture placement offsets to alignment)
  [switch]$DiagGetDevLog,  # J9h: RTC_DIAG_GETDEV_LOG=1 (log GetDevice on wrapped children)
  [switch]$DiagSigNoFwd,   # J9h: RTC_DIAG_SIG_NOFWD=1 (do not forward fence Signals to PC)
  [switch]$DiagWatchdogQuit, # J9h: RTC_DIAG_WATCHDOG_QUIT=1 (set title watchdog quit byte every 500ms)
  [switch]$DiagFlipThreads, # J9h: RTC_DIAG_FLIP_THREADS=1 (thread RIP/stack dump at DEVLOST)
  [switch]$BurstCommit,    # J9h: RTC_DEV_BURST_COMMIT=1 (redirect late slot-133 placements to committed)
  [switch]$DiagRealDevHook, # J9h: RTC_DIAG_REALDEV_HOOK=1 (vtable-clone hook on real device/queues)
  [int]$BurstFrom = 3900,  # J9h: RTC_DEV_BURST_FROM threshold (slot-133 call number)
  [switch]$CommitLayoutUnknown, # J9h: RTC_DEV_COMMIT_LAYOUT_UNKNOWN=1 (strip layout in committed fallbacks)
  [int]$PollMs = 200,      # J9g: RTC_DIAG_POLL_MS (devwatch poll interval for diag runs)
  [int]$SkipViews = 0,     # J8 bisect: bit0=skip PC SRV forward, bit1=skip UAV forward
  [switch]$NoFenceMonotonic,# A/B control: fence mirror writes -1 verbatim (old path; clamp is prod default since S4)
  [switch]$NoReservedOk,    # A/B: old refusal of MEM_RESERVE VAs
  [switch]$NoReserveCommit, # A/B: no 64 KiB window before the PC heap open
  [switch]$NoAlloc2NoPoison,# A/B: forward the poisoned allocation info verbatim
  [switch]$NoDepthUavXlat,  # A/B: console flags verbatim (reproduces IMG+0x14a6390)
  [switch]$NoHeapFallback,  # A/B: restore the early E_INVALIDARG on a failed heap open (D4a OFF)
  [switch]$NoComputePso,    # I2: RTC_DEV_COMPUTE_PSO=0 (no substitute compute PSO translation)
  [switch]$NoSwizzle,       # RTC_SLOT85_LAYOUT=standard instead of swizzle
  [switch]$RowMajorLayout,  # J9h: RTC_SLOT85_LAYOUT=rowmajor (ROW_MAJOR on cross-adapter placed textures)
  [switch]$AllCommitted,    # J9h: RTC_DEV_ALL_COMMITTED=1 (zero heap opens; all slot-133 placements committed)
  [switch]$DiagWarp,        # J9h: RTC_DIAG_WARP=1 (real device on WARP software adapter)
  [switch]$NoFramePace,     # J9h: RTC_FRAMEPACE_X=0 (framepace A/B control)
  [switch]$DiagHrDr,        # J9h: RTC_DIAG_HRDR=1 (DR0 ring on title HR-check wrapper)
  [switch]$DiagHrDr2,       # J9h: RTC_DIAG_HRDR2=1 (cold DR0 at checkpoint queue-create call)
  [switch]$DiagHrDr3,       # J9h: RTC_DIAG_HRDR3=1 (cold DR0 on d3d12.dll D3D12CreateDevice)
  [switch]$DiagQCreateSink, # J9h: RTC_DIAG_QCREATE_SINK_AFTER=6 (sink late real-device queue creates)
  [switch]$DiagHrDr4,       # J9h: RTC_DIAG_HRDR4=1 (DR0 on D3D12Core CreateCommandQueue impl)
  [switch]$NoCmdSig,        # J9h: RTC_DEV_CMDSIG_SKIP=1 (fail command-signature creates, no forward)
  [switch]$SigClamp,        # J9h: RTC_DEV_SIG_CLAMP=1 (forward monotonic-clamped Signal values)
  [switch]$PsoSkip,         # J9h: RTC_DEV_PSO_SKIP=1 (fail compute-PSO creates, no forward)
  [switch]$PsoSubstAll,     # J9h: RTC_DEV_PSO_SUBST_ALL=1 (substitute every compute PSO with cached blob)
  [switch]$PoolDemand,      # J9h: RTC_POOL_COMMIT=demand (SEC_RESERVE pool sections; low-commit survival test)
  [switch]$DebugLayer,      # RTC_D3D12_DEBUG=1 (DIAG-cold; validation messages only)
  [switch]$CppLauncher,     # R1: run build/msvc-release/bridge_launcher.exe instead of the Rust oracle
  [switch]$InfoQ,           # I1: RTC_D3D12_DEBUG=2 (breaks cleared); pair with -DiagDevWatch to drain info queue
  [switch]$Audit,           # RTC_VT_AUDIT=1
  [switch]$Oneshot,         # RTC_DIAG_APU_ONESHOT=1
  [switch]$NoBridge,        # RTC_APU_ACP_XAPU_BRIDGE=0
  [int]$Frames = 960,
  [int]$TimeoutSec = 60,
  [int]$CooldownSec = 10,
  [double]$MinCommitGiB = 12
)
$ErrorActionPreference = "Continue"
$root = Split-Path -Parent (Split-Path -Parent $PSScriptRoot)
$evid = Join-Path $root "docs/evidence/$Tag"
New-Item -ItemType Directory -Force -Path $evid | Out-Null

function FreeCommitGiB {
  $os = Get-CimInstance Win32_OperatingSystem
  return [math]::Round($os.FreeVirtualMemory / 1MB, 2)
}
$free0 = FreeCommitGiB
if ($free0 -lt $MinCommitGiB) { Write-Host "PREFLIGHT REFUSE free=$free0 GiB min=$MinCommitGiB"; exit 3 }
$stale = @(Get-Process -Name rtc-launcher,bridge_launcher,game_scarlett_master -ErrorAction SilentlyContinue)
if ($stale.Count -gt 0) { Write-Host "PREFLIGHT REFUSE stale: $($stale.Id -join ',')"; exit 4 }
# The proxy typed log is per-pid and append-only; a recycled PID inherits a previous run's
# counters and doubles the census (MEASURED r1-cpp4: placed 452 instead of 226). One bounded
# run at a time means every existing rtc-typed log belongs to a dead run: clear them.
Get-ChildItem -Path $env:TEMP -Filter 'rtc-typed-*.log' -ErrorAction SilentlyContinue |
  ForEach-Object { Remove-Item -LiteralPath $_.FullName -Force -ErrorAction SilentlyContinue }

# --- production stack (keep in sync with docs/STATUS.md "Reproduction") ---
$env:RTC_FRAMEPACE_X= if ($NoFramePace) { "0" } else { "1" }; $env:RTC_GFX_DEVICE="real"; $env:RTC_GFX_VM="precedent"
$env:RTC_CRED_FACTORY="object"; $env:RTC_DEV_SLOT85_IMPL="1"; $env:RTC_SLOT85_HEAP="section"
$env:RTC_SLOT85_LAYOUT = if ($RowMajorLayout) { "rowmajor" } elseif ($NoSwizzle) { "standard" } else { "swizzle" }
$env:RTC_SLOT85_MSAA="committed"
$env:RTC_PHYS_MAP_ALIGN="reservation"; $env:RTC_DEV_ALLOC2="1"; $env:RTC_DESC_HEAP_ABI="1"
$env:RTC_DESC_HEAP_SKIP_ASSERT="1"; $env:RTC_SLOT25_ARGS="1"; $env:RTC_DEV_COMMITTED3="1"
$env:RTC_SPAN_SKIP_ASSERT="1"; $env:RTC_MARK_SKIP_ASSERT = if ($MarkRet) { "2" } else { "1" }; $env:RTC_ALLOC_SKIP_ASSERT="1"; $env:RTC_DIAG_CPP_THROW="1"; $env:RTC_DEV_COMPUTE_PSO="1"
$env:RTC_DEV_COMPUTE_PSO_SUBSTITUTE="0x9568"; $env:RTC_DEV_CMDSIG_XLAT="1"
$env:RTC_DEV_PAGE_POOL="1"; $env:RTC_DEV_SAMPLER_UNBOUNDED="1"
$env:RTC_PROXY_FWD_GFX_X_D3D12SERIALIZEVERSIONEDROOTSIGNATURE="1"
$env:RTC_DIAG_ROOT_SIG="1"; $env:RTC_DEV_CBV_RAW="1"; $env:RTC_MAP_PLACEHOLDER="late"
$env:RTC_APU="2"; $env:RTC_APU_XAPU_PIPELINE="1"
$env:RTC_APU_ACP_XAPU_BRIDGE = if ($NoBridge) { "0" } else { "1" }
$env:RTC_APU_BRIDGE_FRAMES="$Frames"
$env:RTC_DIAG_FAULT_CTX="1"; $env:RTC_DIAG_PAGE_LEDGER="1"; $env:RTC_DIAG_BREAKCTX="1"
$env:RTC_SLOT85_HEAP_CACHE="1"
$env:RTC_DEV_CLEAR_RETRY="1"
$env:RTC_DEV_UAV_ARGS="1"
$env:RTC_DIAG_MEMSET_GUARD="1"
$env:RTC_XG_COMPUTER = if ($LegacyXg) { "tiling" } else { "full" }
$env:RTC_XMEM_SCATTER_MIXED = if ($NoMixed) { "0" } else { "1" }
$env:RTC_ALLOC_INFO_FORMAT_EXACT = if ($NoAllocExact) { "0" } else { "1" }
$env:RTC_DEV_CMDLIST_LAYOUT = if ($NoCmdList) { "0" } else { "1" }
$env:RTC_SLOT25_TRACE = if ($Slot25Trace) { "1" } else { "0" }
$env:RTC_DIAG_PSO_CREATE = if ($DiagPsoCreate) { "1" } else { "0" }
$env:RTC_DIAG_PSO_THREAD = if ($DiagPsoThread) { "1" } else { "0" }
$env:RTC_DIAG_DRAIN_CTX = if ($DiagDrainCtx) { "1" } else { "0" }
$env:RTC_DIAG_FENCE_TRACE = if ($DiagFenceTrace) { "1" } else { "0" }
$env:RTC_DIAG_VERIFY_CTX = if ($DiagVerifyCtx) { "1" } else { "0" }
$env:RTC_DIAG_DEV_WATCH = if ($DiagDevWatch) { "1" } else { "0" }
$env:RTC_DIAG_PC_RING = if ($DiagPcRing) { "1" } else { "0" }
$env:RTC_DIAG_RES_WRAP = if ($DiagResWrap) { "1" } else { "0" }
$env:RTC_DIAG_TRACE = if ($DiagTrace) { "1" } else { "0" }
$env:RTC_DIAG_MARK_DR = if ($DiagMarkDr) { "1" } else { "0" }
$env:RTC_DEV_VIEW_SKIP = if ($ViewSkip) { "1" } else { "0" }
$env:RTC_DEV_NULLSRV_SKIP = if ($NullSrvSkip) { "1" } else { "0" }
$env:RTC_DEV_BUFSRV0_SKIP = if ($BufSrv0Skip) { "1" } else { "0" }
$env:RTC_DEV_PLACED_CLEAR_DROP = if ($PlacedClearDrop) { "1" } else { "0" }
$env:RTC_DEV_MARK133_SKIP = if ($Mark133Skip) { "1" } else { "0" }
$env:RTC_DEV_DEPTH_SRV = if ($NoDepthSrv) { "0" } else { "1" }
$env:RTC_DEV_TEX_ALIGN = if ($TexAlign) { "1" } else { "0" }
$env:RTC_DIAG_GETDEV_LOG = if ($DiagGetDevLog) { "1" } else { "0" }
$env:RTC_DIAG_SIG_NOFWD = if ($DiagSigNoFwd) { "1" } else { "0" }
$env:RTC_DIAG_WATCHDOG_QUIT = if ($DiagWatchdogQuit) { "1" } else { "0" }
$env:RTC_DEV_COMMIT_LAYOUT_UNKNOWN = if ($CommitLayoutUnknown) { "1" } else { "0" }
$env:RTC_DIAG_FLIP_THREADS = if ($DiagFlipThreads) { "1" } else { "0" }
$env:RTC_DEV_BURST_COMMIT = if ($BurstCommit) { "1" } else { "0" }
$env:RTC_DEV_BURST_FROM = "$BurstFrom"
$env:RTC_DIAG_REALDEV_HOOK = if ($DiagRealDevHook) { "1" } else { "0" }
$env:RTC_DEV_ALL_COMMITTED = if ($AllCommitted) { "1" } else { "0" }
$env:RTC_DIAG_WARP = if ($DiagWarp) { "1" } else { "0" }
$env:RTC_DIAG_HRDR = if ($DiagHrDr) { "1" } else { "0" }
$env:RTC_DIAG_HRDR2 = if ($DiagHrDr2) { "1" } else { "0" }
$env:RTC_DIAG_HRDR3 = if ($DiagHrDr3) { "1" } else { "0" }
$env:RTC_DIAG_QCREATE_SINK_AFTER = if ($DiagQCreateSink) { "6" } else { "-1" }
$env:RTC_DIAG_HRDR4 = if ($DiagHrDr4) { "1" } else { "0" }
$env:RTC_DEV_CMDSIG_SKIP = if ($NoCmdSig) { "1" } else { "0" }
$env:RTC_DEV_SIG_CLAMP = if ($SigClamp) { "1" } else { "0" }
$env:RTC_DEV_PSO_SKIP = if ($PsoSkip) { "1" } else { "0" }
$env:RTC_DEV_PSO_SUBST_ALL = if ($PsoSubstAll) { "1" } else { "0" }
$env:RTC_DIAG_POLL_MS = "$PollMs"
$env:RTC_DIAG_DRED = if ($DiagDred) { "1" } else { "0" }
$env:RTC_OBJ_FREE = if ($ObjFree) { "1" } else { "0" }
$env:RTC_DIAG_SKIPVIEWS = "$SkipViews"
$env:RTC_DEV_COMPUTE_PSO = if ($NoComputePso) { "0" } else { "1" }
$env:RTC_FENCE_MIRROR_MONOTONIC = if ($NoFenceMonotonic) { "0" } else { "1" }
# C3: proven B3 contract fixes are PRODUCTION defaults; the -No* switches keep the old path.
$env:RTC_SLOT85_RESERVED_OK = if ($NoReservedOk) { "0" } else { "1" }
$env:RTC_SLOT85_RESERVE_COMMIT = if ($NoReserveCommit) { "0" } else { "1" }
$env:RTC_ALLOC2_NO_POISON = if ($NoAlloc2NoPoison) { "0" } else { "1" }
# C5: closed 5/5 ON vs 4/5 OFF; production default ON, -NoDepthUavXlat keeps the console flags.
$env:RTC_SLOT85_DEPTH_UAV_XLAT = if ($NoDepthUavXlat) { "0" } else { "1" }
# D4a: promoted after 5/5 ON vs 3/5 OFF reproduction; -NoHeapFallback keeps the old path.
$env:RTC_SLOT85_HEAP_FALLBACK = if ($NoHeapFallback) { "0" } else { "1" }
$env:RTC_D3D12_DEBUG = if ($InfoQ) { "2" } elseif ($DebugLayer) { "1" } else { "0" }
$env:RTC_VT_AUDIT = if ($Audit) { "1" } else { "0" }
$env:RTC_DIAG_APU_ONESHOT = if ($Oneshot) { "1" } else { "0" }
# explicit OFF (no stale inheritance)
$env:RTC_XG_TILING_EXACT="0"; $env:RTC_XMEM_SCATTER_LOCK="0"; $env:RTC_DIAG_SCATTER_RACE="0"
$env:RTC_DIAG_CREATE_LOG="0"; $env:RTC_POOL_COMMIT= if ($PoolDemand) { "demand" } else { "0" }
$env:RTC_APU_SKIP_ASSERT="0"
# B0: let the launcher dump hang threads 5 s BEFORE the runner's hard kill; otherwise the
# runner wins the race and no hang-<pid>.log is written (MEASURED b3-off-control).
$env:RTC_PREFLIGHT_COMMIT_MB="8192"; $env:RTC_RUN_TIMEOUT_S="$([Math]::Max(1, $TimeoutSec - 5))"

$mode = @()
$mode += if ($LegacyXg) { "xg-tiling" } else { "xg-full" }
$mode += if ($NoMixed) { "no-mixed" } else { "mixed" }
$mode += if ($NoAllocExact) { "no-alloc-exact" } else { "alloc-exact" }
$mode += if ($NoCmdList) { "cmdlist-old" } else { "cmdlist-console" }
if ($Slot25Trace) { $mode += "slot25-trace" }
if ($DiagPsoCreate) { $mode += "diag-pso" }
if ($DiagPsoThread) { $mode += "diag-pso-thread" }
if ($DiagDrainCtx) { $mode += "diag-drain-ctx" }
if ($DiagFenceTrace) { $mode += "diag-fence-trace" }
if ($DiagVerifyCtx) { $mode += "diag-verify-ctx" }
if ($DiagDevWatch) { $mode += "diag-dev-watch" }
if ($DiagPcRing) { $mode += "diag-pc-ring" }
if ($DiagResWrap) { $mode += "diag-res-wrap" }
if ($DiagTrace) { $mode += "diag-trace" }
if ($DiagDred) { $mode += "diag-dred" }
if ($ObjFree) { $mode += "obj-free" }
if ($MarkRet) { $mode += "mark-ret" }
if ($DiagMarkDr) { $mode += "diag-markdr" }
if ($ViewSkip) { $mode += "view-skip" }
if ($NullSrvSkip) { $mode += "nullsrv-skip" }
if ($BufSrv0Skip) { $mode += "bufsrv0-skip" }
if ($PlacedClearDrop) { $mode += "placed-clear-drop" }
if ($Mark133Skip) { $mode += "mark133-skip" }
if ($NoDepthSrv) { $mode += "no-depth-srv" }
if ($TexAlign) { $mode += "tex-align" }
if ($DiagGetDevLog) { $mode += "diag-getdevlog" }
if ($DiagSigNoFwd) { $mode += "diag-signofwd" }
if ($DiagWatchdogQuit) { $mode += "diag-wdquit" }
if ($CommitLayoutUnknown) { $mode += "commit-layout-unknown" }
if ($DiagFlipThreads) { $mode += "diag-flipthreads" }
if ($BurstCommit) { $mode += "burst-commit$BurstFrom" }
if ($DiagRealDevHook) { $mode += "diag-realdevhook" }
if ($SkipViews -ne 0) { $mode += "skipviews$SkipViews" }
if ($NoFenceMonotonic) { $mode += "no-fence-monotonic" }
if ($NoReservedOk) { $mode += "no-reserved-ok" }
if ($NoReserveCommit) { $mode += "no-reserve-commit" }
if ($NoAlloc2NoPoison) { $mode += "no-alloc2-no-poison" }
if ($NoDepthUavXlat) { $mode += "no-depth-uav-xlat" }
if ($NoHeapFallback) { $mode += "no-heap-fallback" }
if ($NoComputePso) { $mode += "no-compute-pso" }
if ($NoSwizzle) { $mode += "no-swizzle" }
if ($RowMajorLayout) { $mode += "rowmajor-layout" }
if ($AllCommitted) { $mode += "all-committed" }
if ($DiagWarp) { $mode += "diag-warp" }
if ($NoFramePace) { $mode += "no-framepace" }
if ($DiagHrDr) { $mode += "diag-hrdr" }
if ($DiagHrDr2) { $mode += "diag-hrdr2" }
if ($DiagHrDr3) { $mode += "diag-hrdr3" }
if ($DiagQCreateSink) { $mode += "diag-qcreatesink" }
if ($DiagHrDr4) { $mode += "diag-hrdr4" }
if ($NoCmdSig) { $mode += "no-cmdsig" }
if ($SigClamp) { $mode += "sig-clamp" }
if ($PsoSkip) { $mode += "pso-skip" }
if ($PsoSubstAll) { $mode += "pso-subst-all" }
if ($PoolDemand) { $mode += "pool-demand" }
if ($InfoQ) { $mode += "infoq-debug2" } elseif ($DebugLayer) { $mode += "debug-layer" }
if ($Audit) { $mode += "vt-audit" }
if ($Oneshot) { $mode += "oneshot" }
if ($NoBridge) { $mode += "no-bridge" }
if ($CppLauncher) { $mode += "cpp-launcher" }
$modeStr = $mode -join "+"
foreach ($n in @("https_proxy","HTTPS_PROXY","http_proxy","HTTP_PROXY","no_proxy","NO_PROXY")) {
  [Environment]::SetEnvironmentVariable($n,$null)
}
$launcher = if ($CppLauncher) { Join-Path $root "build/msvc-release/bridge_launcher.exe" } else { Join-Path $root "rtc/target/x86_64-pc-windows-msvc/release/rtc-launcher.exe" }
if ($CppLauncher -and -not (Test-Path $launcher)) { Write-Host "CPP LAUNCHER MISSING $launcher"; exit 6 }
$cfg = Join-Path $root "rtc/config/layer.toml"
$out = Join-Path $evid "launcher.out.txt"; $err = Join-Path $evid "launcher.err.txt"
# MODE goes to its OWN file so Start-Process redirection cannot clobber it
"MODE $modeStr TIMEOUT $TimeoutSec FREE_BEFORE $free0 FRAMES $Frames" | Set-Content -Encoding utf8 (Join-Path $evid "mode.txt")
Write-Host "=== bounded tag=$Tag mode=$modeStr free=$free0 ==="
$sw=[Diagnostics.Stopwatch]::StartNew()
$p = Start-Process -FilePath $launcher -ArgumentList $cfg -PassThru -RedirectStandardOutput $out -RedirectStandardError $err
if (-not $p) { Write-Host "START FAILED"; exit 5 }
$timedOut=$false
if (-not $p.WaitForExit($TimeoutSec*1000)) { $timedOut=$true; & taskkill /T /F /PID $p.Id | Out-Null }
$sw.Stop()
# PowerShell 5.1's Start-Process -PassThru hands back a Process whose ExitCode is empty, so the
# authoritative number is the launcher's own TARGET line (GetExitCodeProcess on the target).
$exitCode = "unknown"
try { $p.WaitForExit(); $p.Refresh(); if ($null -ne $p.ExitCode) { $exitCode = $p.ExitCode } } catch { }
$duration=[math]::Round($sw.Elapsed.TotalSeconds,2)
# D0: the post-run wait is the cooldown AND the settle time for the commit measurement.
Start-Sleep -Seconds $CooldownSec
$free1=FreeCommitGiB
$text = Get-Content -Raw -Encoding utf8 $out
$te=[regex]::Match($text,"TARGET exit_code=(-?\d+)"); if ($te.Success) { $exitCode=[long]$te.Groups[1].Value }
elseif ($timedOut) { $exitCode="killed" }   # launcher killed before it could read the target's code
"EXIT $exitCode TIMEOUT $timedOut DURATION_SEC $duration FREE_AFTER $free1" | Add-Content -Encoding utf8 $out
$m=[regex]::Match($text,"target pid (\d+)"); $pid_= if($m.Success){$m.Groups[1].Value}else{""}
$t0=[regex]::Match($text,"T0 tick_ms=(\d+)"); $t0ms= if($t0.Success){[long]$t0.Groups[1].Value}else{0}
$typed = if($pid_){Join-Path $env:TEMP "rtc-typed-$pid_.log"}else{""}
# B0: a post-fatal hang leaves the thread dump next to the launcher's own logs; keep it with the run.
$hang = if ($pid_) { Join-Path $env:LOCALAPPDATA "rtc/logs/hang-$pid_.log" } else { "" }
if ($hang -and (Test-Path $hang)) { Copy-Item -Force $hang (Join-Path $evid "hang-$pid_.log") }
# --- per-run regression guards + E1k ---
$g=@{ "1d52fa1"=0; "555e3b1"=0; "f2cc4b"=0; "6eb888"=0; "51fbd71"=0; "344196"=0; "56b69"=0; "5707b8c"=0; "abfe1b"=0; "34c0bd"=0; "14a6390"=0; "2474606"=0; "131a2ad"=0 }
$placed=0; $committed=0; $scatterOk=0; $firsttick=0; $firstMs=0; $lastMs=0; $unaligned=0; $sentinel=0; $skip=0; $reserveWindows=0
$fatal=0
$fatalEvents=@{}
$skipTs=@{}
$wall="unknown"
if ($typed -and (Test-Path $typed)) {
  $seenFirst = $false
  foreach ($line in [System.IO.File]::ReadLines($typed)) {
    foreach ($k in @($g.Keys)) { if ($line.Contains("at=IMG+0x$k")) { $g[$k]++ } }
    if ($line.Contains("REAL CreatePlacedResource hr=0x0")) { $placed++ }
    if ($line.Contains("committed state=")) { $committed++ }
    if ($line.StartsWith("CALL typed XMemMapPhysicalPagesScatter") -and $line.Contains("ret=1 gle=0")) { $scatterOk++ }
    if ($line.Contains("VEH skip console assert") -or $line.Contains("VEH memset-null guard")) { $skip++; $stm=[regex]::Match($line,"t_ms=(\d+)"); if ($stm.Success) { $skipTs[$stm.Groups[1].Value]=$true } }
    if ($line.Contains("target=0xffffffff00000001")) { $sentinel++ }
    $tm=[regex]::Match($line,"t_ms=(\d+)"); if ($tm.Success) { $lastMs=[long]$tm.Groups[1].Value }
    if ($line.Contains("E1K firsttick")) { $firsttick++; $seenFirst=$true; if ($tm.Success) { $firstMs=[long]$tm.Groups[1].Value } }
    # A1: the t_ms field sits between "VEH"/"UEF reached" and "code=", so match the code, not the prefix.
    # J9: fatal = UNHANDLED events only (STATUS gate intent): UEF always; AV always;
    # int3 counted once per distinct t_ms and excluded when the same t_ms has a
    # VEH-skip line (handled console asserts the layer intentionally skips).
    if ($seenFirst -and $line.Contains("UEF reached")) { $fatal++ }
    if ($seenFirst -and $line.StartsWith("VEH t_ms=") -and ($line.Contains("code=0x80000003") -or $line.Contains("code=0xc0000005"))) {
      $em=[regex]::Match($line,"t_ms=(\d+)"); if ($em.Success) { $fatalEvents[$em.Groups[1].Value]=$true }
    }
    $pn=[regex]::Match($line,"PAGENUM .*unaligned=(\d+)"); if ($pn.Success) { $unaligned=[Math]::Max($unaligned,[int]$pn.Groups[1].Value) }
    $rw=[regex]::Match($line,"RESERVE_WINDOWS n=(\d+)"); if ($rw.Success) { $reserveWindows=[Math]::Max($reserveWindows,[int]$rw.Groups[1].Value) }
    $w=[regex]::Match($line,"at=(IMG\+0x[0-9a-f]+) last_typed_call"); if ($w.Success) { $wall=$w.Groups[1].Value }
  }
  # J9: finalize fatal = UEF count + distinct unhandled VEH events (see loop notes).
  $fatal += @($fatalEvents.Keys | Where-Object { -not $skipTs.ContainsKey($_) }).Count
}
# Evidence keeps only the filtered extract; the raw per-call typed.log stays in %TEMP%
# (raw logs were 28-58 MB each and bloated docs/evidence past 1 GB).
if ($typed -and (Test-Path $typed)) {
  $keep = 'VEH|UEF|DEVREMOVED|DEVLOST|DRED|CPPTHROW code=|RESWRAP INVALID|PCRING WALL|RESFR WALL|E1K firsttick|PSO THREAD WALL|SUBST|FALLBACK|ONESHOT|MARKOBJ|MARKDR|SRVANOM|VIEWANOM|VIEWCAP|HEAPCAP|MARKREDIR|ALIGNMIS|GETDEV|PHYSFAIL|FLIPTHR|BURSTREDIR|REALDEV|PHYSRING|PHYSRINGCHK|INFOQ|ALLCOMMIT|WARP|HRDR|HRDR3DEV|HRDR4RING|CMDSIGSKIP|REALDEVCOUNTS'
  [System.IO.File]::ReadLines($typed) | Where-Object { $_ -match $keep } |
    Set-Content -Encoding utf8 (Join-Path $evid "typed-extract.txt")
}
# E1k survival: fatal-after-firsttick => OPEN; else (lastMs-firstMs) or (duration - time-to-firsttick)
$survivalMs = 0
if ($firsttick -gt 0 -and $firstMs -gt 0) {
  if ($lastMs -gt $firstMs) { $survivalMs = $lastMs - $firstMs }
  elseif ($t0ms -gt 0) { $survivalMs = [long]($duration*1000) - ($firstMs - $t0ms) }
}
# An unhandled exception code in the target's exit status is fatal even if no VEH line was flushed.
$exitFatal = ($exitCode -eq 2147483651) -or ($exitCode -eq 3221225477) -or ($exitCode -eq 3221226505)
$e1k = if ($firsttick -eq 0) { "OPEN-no-firsttick" } elseif ($fatal -gt 0 -or $exitFatal -or (@($g["5707b8c"], $g["abfe1b"], $g["34c0bd"], $g["14a6390"], $g["2474606"]) | Where-Object { $_ -gt 0 })) { "OPEN-fatal" } elseif ($survivalMs -ge 2000) { "PASS-candidate" } else { "OPEN-short" }
# With the per-call trace off, create/scatter counts have no source lines: report -1 (n/a),
# never a fake 0. Guards/firsttick/fatal come from cold trace_try lines and stay valid.
if (-not $DiagTrace) { $placed=-1; $committed=-1; $scatterOk=-1; $reserveWindows=-1 }
$sum = "BOUNDED pid=$pid_ mode=$modeStr exit=$exitCode timeout=$timedOut wall=$wall dur=$duration free_after=$free1 placed=$placed committed=$committed scatter_ok=$scatterOk firsttick=$firsttick survival_ms=$survivalMs fatal=$fatal e1k=$e1k skipassert=$skip sentinel=$sentinel pagenum_unaligned=$unaligned reserve_windows=$reserveWindows guards[1d52fa1=$($g['1d52fa1']) 555e3b1=$($g['555e3b1']) f2cc4b=$($g['f2cc4b']) 6eb888=$($g['6eb888']) 51fbd71=$($g['51fbd71']) 344196=$($g['344196']) 56b69=$($g['56b69']) 5707b8c=$($g['5707b8c']) abfe1b=$($g['abfe1b']) 34c0bd=$($g['34c0bd']) 14a6390=$($g['14a6390']) 2474606=$($g['2474606']) 131a2ad=$($g['131a2ad'])]"
$sum | Add-Content -Encoding utf8 (Join-Path $evid "summary.txt")
Write-Host $sum
