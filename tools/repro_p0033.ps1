# P-0033 series: one configuration per invocation, N runs, guards counted per run.
# Base flag stack = docs/STATUS.md. Only $Pool (and the diagnostics) change between series.
param(
  [int]$Runs = 5,
  [string]$Tag = "p-0033",
  [ValidateSet("whole", "demand")][string]$Pool = "whole",
  [int]$Frames = 960,
  [switch]$CommitTrace, [switch]$Console
)
$ErrorActionPreference = "Continue"
$root = Split-Path -Parent $PSScriptRoot
$evid = Join-Path $root "docs/evidence/$Tag"
New-Item -ItemType Directory -Force -Path $evid | Out-Null

# --- base stack (docs/STATUS.md) ---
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
$env:RTC_APU_XAPU_PIPELINE = "1"; $env:RTC_APU_ACP_XAPU_BRIDGE = "1"; $env:RTC_APU_BRIDGE_FRAMES = "$Frames"
# --- diagnostics of THIS series (all default OFF in code) ---
$env:RTC_DIAG_FAULT_CTX = "1"
$env:RTC_DIAG_PAGE_LEDGER = "1"
$env:RTC_DIAG_BREAKCTX = "1"
# P-0036: console descriptor-heap contract (default OFF in code)
if ($Console) { $env:RTC_DESC_HEAP_CONSOLE = "1" } else { Remove-Item Env:RTC_DESC_HEAP_CONSOLE -ErrorAction SilentlyContinue }
$env:RTC_PREFLIGHT_COMMIT_MB = "8192"
# a hang is recorded as RUN_TIMEOUT (exit 4) instead of blocking the series
$env:RTC_RUN_TIMEOUT_S = "240"
$env:RTC_POOL_COMMIT = $Pool
if ($CommitTrace) { $env:RTC_COMMIT_TRACE = "1" } else { Remove-Item Env:RTC_COMMIT_TRACE -ErrorAction SilentlyContinue }
Remove-Item Env:RTC_APU_SKIP_ASSERT -ErrorAction SilentlyContinue
Remove-Item Env:RTC_DIAG_APU_ONESHOT -ErrorAction SilentlyContinue

function GuardEvents([string]$path, [string]$rva) {
  if (-not (Test-Path $path)) { return -1 }
  $keys = @{}
  $pat = "at=IMG+0x" + $rva
  foreach ($line in [System.IO.File]::ReadLines($path)) {
    if ($line.Contains($pat)) {
      $m = [regex]::Match($line, "key=(0x[0-9a-f]+)")
      if ($m.Success) { $keys[$m.Groups[1].Value] = 1 }
    }
  }
  return $keys.Count
}

function CountHits([string]$path, [string]$needle) {
  if (-not (Test-Path $path)) { return 0 }
  $n = 0
  foreach ($line in [System.IO.File]::ReadLines($path)) { if ($line.Contains($needle)) { $n++ } }
  return $n
}

$csv = Join-Path $evid "commit.csv"
if (-not (Test-Path $csv)) {
  "run,pid,mode,free_before_mb,free_after_mb,exit_code,wall,guard_1d52fa1,guard_6eb888,guard_555e3b1,slot85_ok,slot85_committed,verdict" |
    Set-Content -Encoding utf8 $csv
}

$launcher = Join-Path $root "rtc/target/x86_64-pc-windows-msvc/release/rtc-launcher.exe"
$cfg = Join-Path $root "rtc/config/layer.toml"

for ($i = 1; $i -le $Runs; $i++) {
  Write-Host "=== run $i/$Runs mode=$Pool ==="
  $out = & $launcher $cfg 2>&1 | ForEach-Object { $_.ToString() }
  $out | Set-Content -Encoding utf8 (Join-Path $evid "run$i.launcher.log")

  $gamePid = ""
  $m = [regex]::Match(($out -join "`n"), "target pid (\d+)")
  if ($m.Success) { $gamePid = $m.Groups[1].Value }
  $freeBefore = ""
  $m = [regex]::Match(($out -join "`n"), "PREFLIGHT free_commit=0x[0-9a-f]+ free_mb=(\d+)")
  if ($m.Success) { $freeBefore = $m.Groups[1].Value }
  $freeAfter = ""
  $m = [regex]::Match(($out -join "`n"), "COMMIT free_before_mb=\d+ free_after_mb=(\d+)")
  if ($m.Success) { $freeAfter = $m.Groups[1].Value }
  $exit = $LASTEXITCODE

  if (-not $gamePid) {
    "$i,,$Pool,$freeBefore,,$exit,NO_PID,0,0,0,0,0,LAUNCH_FAILED" | Add-Content -Encoding utf8 $csv
    Write-Host "  no pid (launcher failed)"; continue
  }

  $typed = Join-Path $env:TEMP "rtc-typed-$gamePid.log"
  $g1 = GuardEvents $typed "1d52fa1"
  $g2 = GuardEvents $typed "6eb888"
  $g3 = GuardEvents $typed "555e3b1"
  $ok = CountHits $typed "REAL CreatePlacedResource hr=0x0"
  $cm = CountHits $typed "committed state="
  $fault = ""
  $m = [regex]::Match((($(if (Test-Path $typed) { [System.IO.File]::ReadAllText($typed) } else { "" }))), "FAULTCTX code=0x[0-9A-F]+ access=\w+ target=(0x[0-9a-f]+) rip=(\S+)")
  if ($m.Success) { $fault = "FAULT " + $m.Groups[1].Value + " " + $m.Groups[2].Value }
  $wall = ""
  $m = [regex]::Match(($(if (Test-Path $typed) { [System.IO.File]::ReadAllText($typed) } else { "" })), "at=(IMG\+0x[0-9a-f]+) last_typed_call")
  if ($m.Success) { $wall = $m.Groups[1].Value }
  if ($fault) { $wall = $fault }
  if (-not $wall) { $wall = "unknown" }

  "$i,$gamePid,$Pool,$freeBefore,$freeAfter,$exit,$wall,$g1,$g2,$g3,$ok,$cm," |
    Add-Content -Encoding utf8 $csv
  Write-Host ("  RUNSUM run={0} pid={1} wall={2} g1d52fa1={3} g6eb888={4} g555e3b1={5} slot85_ok={6} committed={7} free_before_mb={8}" -f `
      $i, $gamePid, $wall, $g1, $g2, $g3, $ok, $cm, $freeBefore)
}
Write-Host "series done -> $csv"
