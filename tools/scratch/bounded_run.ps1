# P-0054/P-0055 stability protocol: ONE bounded launch, preflight + hard timeout + cooldown.
# No parallel runs, no mass DR, no unbounded series. Logs the flag mode in the launcher log.
param(
  [string]$Tag = "p-0054-confirm",
  [switch]$XgFull,
  [switch]$XgMixed,
  [switch]$Slot25Trace,
  [switch]$AllocExact,
  [switch]$CmdListLayout,
  [switch]$DiagPsoCreate,
  [int]$TimeoutSec = 60,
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
if ($free0 -lt $MinCommitGiB) {
  Write-Host "PREFLIGHT REFUSE free=$free0 GiB min=$MinCommitGiB GiB"; exit 3
}
$stale = @(Get-Process -Name rtc-launcher,game_scarlett_master -ErrorAction SilentlyContinue)
if ($stale.Count -gt 0) {
  Write-Host "PREFLIGHT REFUSE stale processes: $($stale.Id -join ',')"; exit 4
}

$env:RTC_FRAMEPACE_X = "1"; $env:RTC_GFX_DEVICE = "real"; $env:RTC_GFX_VM = "precedent"
$env:RTC_CRED_FACTORY = "object"; $env:RTC_DEV_SLOT85_IMPL = "1"; $env:RTC_SLOT85_HEAP = "section"
$env:RTC_SLOT85_LAYOUT = "swizzle"; $env:RTC_SLOT85_MSAA = "committed"
$env:RTC_PHYS_MAP_ALIGN = "reservation"; $env:RTC_DEV_ALLOC2 = "1"; $env:RTC_DESC_HEAP_ABI = "1"
$env:RTC_DESC_HEAP_SKIP_ASSERT = "1"; $env:RTC_SLOT25_ARGS = "1"; $env:RTC_DEV_COMMITTED3 = "1"
$env:RTC_SPAN_SKIP_ASSERT = "1"; $env:RTC_DIAG_CPP_THROW = "1"; $env:RTC_DEV_COMPUTE_PSO = "1"
$env:RTC_DEV_COMPUTE_PSO_SUBSTITUTE = "0x9568"; $env:RTC_DEV_CMDSIG_XLAT = "1"
$env:RTC_DEV_PAGE_POOL = "1"; $env:RTC_DEV_SAMPLER_UNBOUNDED = "1"
$env:RTC_PROXY_FWD_GFX_X_D3D12SERIALIZEVERSIONEDROOTSIGNATURE = "1"
$env:RTC_DIAG_ROOT_SIG = "1"; $env:RTC_DEV_CBV_RAW = "1"; $env:RTC_TEX_COMPUTER = "linear"
$env:RTC_MAP_PLACEHOLDER = "late"; $env:RTC_APU = "2"
$env:RTC_APU_XAPU_PIPELINE = "1"; $env:RTC_APU_ACP_XAPU_BRIDGE = "1"; $env:RTC_APU_BRIDGE_FRAMES = "960"
$env:RTC_DIAG_FAULT_CTX = "1"; $env:RTC_DIAG_PAGE_LEDGER = "1"; $env:RTC_DIAG_BREAKCTX = "1"
$env:RTC_SLOT85_HEAP_CACHE = "1"
$env:RTC_XG_COMPUTER = if ($XgFull) { "full" } else { "tiling" }
$env:RTC_XMEM_SCATTER_MIXED = if ($XgMixed) { "1" } else { "0" }
$env:RTC_SLOT25_TRACE = if ($Slot25Trace) { "1" } else { "0" }
$env:RTC_ALLOC_INFO_FORMAT_EXACT = if ($AllocExact) { "1" } else { "0" }
$env:RTC_DEV_CMDLIST_LAYOUT = if ($CmdListLayout) { "1" } else { "0" }
$env:RTC_DIAG_PSO_CREATE = if ($DiagPsoCreate) { "1" } else { "0" }
$env:RTC_XG_TILING_EXACT = "0"; $env:RTC_XMEM_SCATTER_LOCK = "0"; $env:RTC_DIAG_SCATTER_RACE = "0"
$env:RTC_DIAG_CREATE_LOG = "0"; $env:RTC_DESC_HEAP_CONSOLE = "0"; $env:RTC_POOL_COMMIT = "0"
$env:RTC_APU_SKIP_ASSERT = "0"; $env:RTC_DIAG_APU_ONESHOT = "0"; $env:RTC_DIAG_HASH_TRACE = "0"
$env:RTC_DIAG_XG_TRACE = "0"
$env:RTC_PREFLIGHT_COMMIT_MB = "8192"; $env:RTC_RUN_TIMEOUT_S = "$TimeoutSec"

$mode = @()
if ($XgFull) { $mode += "xg-full" }
if ($XgMixed) { $mode += "mixed" }
if ($Slot25Trace) { $mode += "slot25-trace" }
if ($AllocExact) { $mode += "alloc-exact" }
if ($CmdListLayout) { $mode += "cmdlist-console" }
if ($DiagPsoCreate) { $mode += "diag-pso-create" }
if ($mode.Count -eq 0) { $mode += "baseline" }
$modeStr = $mode -join "+"
# Windows PowerShell passes a case-insensitive env dictionary to Start-Process;
# proxy variables inherited as both http_proxy and HTTP_PROXY collide. Drop them.
foreach ($n in @("https_proxy", "HTTPS_PROXY", "http_proxy", "HTTP_PROXY", "no_proxy", "NO_PROXY")) {
  [Environment]::SetEnvironmentVariable($n, $null)
}
$launcher = Join-Path $root "rtc/target/x86_64-pc-windows-msvc/release/rtc-launcher.exe"
$cfg = Join-Path $root "rtc/config/layer.toml"
$out = Join-Path $evid "launcher.out.txt"
$err = Join-Path $evid "launcher.err.txt"
$slot25Path = Join-Path $env:LOCALAPPDATA "rtc/logs/slot25.log"
$slot25Start = if (Test-Path $slot25Path) { (Get-Item $slot25Path).Length } else { 0 }

"MODE $modeStr TIMEOUT $TimeoutSec FREE_BEFORE $free0" | Set-Content -Encoding utf8 $out
Write-Host "=== bounded run tag=$Tag mode=$modeStr free_before=$free0 ==="
$sw = [Diagnostics.Stopwatch]::StartNew()
$p = Start-Process -FilePath $launcher -ArgumentList $cfg -PassThru -RedirectStandardOutput $out -RedirectStandardError $err
if (-not $p) { Write-Host "START FAILED"; exit 5 }
$timedOut = $false
if (-not $p.WaitForExit($TimeoutSec * 1000)) {
  $timedOut = $true
  & taskkill /T /F /PID $p.Id | Out-Null
}
$sw.Stop()
$p.Refresh()
$exitCode = $p.ExitCode
$duration = [math]::Round($sw.Elapsed.TotalSeconds, 2)
Start-Sleep -Seconds 10
$free1 = FreeCommitGiB
"EXIT $exitCode TIMEOUT $timedOut DURATION_SEC $duration FREE_AFTER $free1" | Add-Content -Encoding utf8 $out
$text = Get-Content -Raw -Encoding utf8 $out
$m = [regex]::Match($text, "target pid (\d+)")
$pid_ = if ($m.Success) { $m.Groups[1].Value } else { "" }
$typed = if ($pid_) { Join-Path $env:TEMP "rtc-typed-$pid_.log" } else { "" }
$slot25 = 0; $slot25Fail = 0; $int3 = 0; $av = 0; $wall = "unknown"
if (Test-Path $slot25Path) {
  $all = [System.IO.File]::ReadAllText($slot25Path)
  if ($all.Length -gt $slot25Start) {
    $fresh = $all.Substring($slot25Start)
    foreach ($line in ($fresh -split "`n")) {
      if ($line.Contains("slot25 count=")) { $slot25++ }
      if ($line.Contains("slot25 count=") -and $line.Contains("size=0xffffffffffffffff")) { $slot25Fail++ }
    }
  }
}
if ($typed -and (Test-Path $typed)) {
  foreach ($line in [System.IO.File]::ReadLines($typed)) {
    if ($line.Contains("slot25 count=")) { $slot25++ }
    if ($line.Contains("slot25 count=") -and $line.Contains("size=0xffffffffffffffff")) { $slot25Fail++ }
    if ($line.Contains("at=IMG+0x344196")) { $int3++ }
    if ($line.Contains("at=IMG+0x56b69")) { $av++ }
    $w = [regex]::Match($line, "at=(IMG\+0x[0-9a-f]+) last_typed_call")
    if ($w.Success) { $wall = $w.Groups[1].Value }
  }
}
"BOUNDED pid=$pid_ exit=$exitCode timeout=$timedOut wall=$wall duration_sec=$duration slot25=$slot25 slot25_fail=$slot25Fail int3_344196=$int3 av_56b69=$av free_after=$free1" |
  Add-Content -Encoding utf8 (Join-Path $evid "summary.txt")
Write-Host "BOUNDED pid=$pid_ exit=$exitCode timeout=$timedOut wall=$wall duration_sec=$duration slot25=$slot25 slot25_fail=$slot25Fail int3_344196=$int3 av_56b69=$av free_after=$free1"
