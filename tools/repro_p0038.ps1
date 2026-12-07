# P-0038/P-0039 series: standard stack + the descriptor-allocator diagnostics and the heap-cache fix.
# Base flag stack = docs/STATUS.md; only the switches below change between series.
param(
  [int]$Runs = 1,
  [string]$Tag = "p-0038",
  [int]$Frames = 960,
  [switch]$Descalloc,
  [string]$Entry = "0x6ebaa0",
  [string]$Entry2 = "",
  [string]$Head = "",
  [switch]$Console,
  [switch]$NoHeapCache,
  [switch]$NoXgComputer,
  [switch]$NoBreakctx,
  [switch]$CreateLog,
  [switch]$ScatterRace,
  [switch]$ScatterLock,
  [switch]$XgExact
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
$env:RTC_DIAG_FAULT_CTX = "1"
$env:RTC_DIAG_PAGE_LEDGER = "1"
if ($NoBreakctx) { Remove-Item Env:RTC_DIAG_BREAKCTX -ErrorAction SilentlyContinue } else { $env:RTC_DIAG_BREAKCTX = "1" }
if ($Console) { $env:RTC_DESC_HEAP_CONSOLE = "1" } else { Remove-Item Env:RTC_DESC_HEAP_CONSOLE -ErrorAction SilentlyContinue }
# P-0042: the heap cache is part of the production stack now; -NoHeapCache reproduces the old path.
if ($NoHeapCache) { Remove-Item Env:RTC_SLOT85_HEAP_CACHE -ErrorAction SilentlyContinue } else { $env:RTC_SLOT85_HEAP_CACHE = "1" }
# P-0045: the 14-slot XGTextureAddressComputer table is part of the production stack now;
# -NoXgComputer reproduces the old 9-slot table and the sentinel execute fault.
$env:RTC_XG_COMPUTER = if ($NoXgComputer) { "legacy" } else { "tiling" }
# P-0048/P-0049: exact tiling and scatter serialization are opt-in gates. They are
# NOT part of the baseline production stack until a verdict puts them there.
if ($XgExact) { $env:RTC_XG_TILING_EXACT = "1" } else { Remove-Item Env:RTC_XG_TILING_EXACT -ErrorAction SilentlyContinue }
if ($ScatterLock) { $env:RTC_XMEM_SCATTER_LOCK = "1" } else { Remove-Item Env:RTC_XMEM_SCATTER_LOCK -ErrorAction SilentlyContinue }
if ($ScatterRace) { $env:RTC_DIAG_SCATTER_RACE = "1" } else { Remove-Item Env:RTC_DIAG_SCATTER_RACE -ErrorAction SilentlyContinue }
if ($CreateLog) { $env:RTC_DIAG_CREATE_LOG = "1" } else { Remove-Item Env:RTC_DIAG_CREATE_LOG -ErrorAction SilentlyContinue }
if ($Descalloc) {
  $env:RTC_DIAG_DESCALLOC = "1"
  $env:RTC_DIAG_DESCALLOC_ENTRY = $Entry
  if ($Entry2 -ne "") { $env:RTC_DIAG_DESCALLOC_ENTRY2 = $Entry2 } else { Remove-Item Env:RTC_DIAG_DESCALLOC_ENTRY2 -ErrorAction SilentlyContinue }
  if ($Head -ne "") { $env:RTC_DIAG_DESCALLOC_HEAD = $Head } else { Remove-Item Env:RTC_DIAG_DESCALLOC_HEAD -ErrorAction SilentlyContinue }
} else {
  Remove-Item Env:RTC_DIAG_DESCALLOC -ErrorAction SilentlyContinue
  Remove-Item Env:RTC_DIAG_DESCALLOC_ENTRY -ErrorAction SilentlyContinue
  Remove-Item Env:RTC_DIAG_DESCALLOC_ENTRY2 -ErrorAction SilentlyContinue
  Remove-Item Env:RTC_DIAG_DESCALLOC_HEAD -ErrorAction SilentlyContinue
}
$env:RTC_PREFLIGHT_COMMIT_MB = "8192"
$env:RTC_RUN_TIMEOUT_S = "240"
Remove-Item Env:RTC_POOL_COMMIT -ErrorAction SilentlyContinue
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
  "run,pid,mode,free_before_mb,free_after_mb,exit_code,wall,guard_1d52fa1,guard_6eb888,guard_555e3b1,guard_f2cc4b,alt_av_25a087d,execute_sentinel,scatter_fail,race_overlap,slot85_ok,slot85_committed,heapcache_hits,descalloc_entries,fault" |
    Set-Content -Encoding utf8 $csv
}

$launcher = Join-Path $root "rtc/target/x86_64-pc-windows-msvc/release/rtc-launcher.exe"
$cfg = Join-Path $root "rtc/config/layer.toml"
$mode = @()
if (-not $NoHeapCache) { $mode += "heapcache" }
if (-not $NoXgComputer) { $mode += "xgtiling" }
if ($ScatterLock) { $mode += "scatterlock" }
if ($ScatterRace) { $mode += "racediag" }
if ($XgExact) { $mode += "xgexact" }
if ($Console) { $mode += "console" }
if ($CreateLog) { $env:RTC_DIAG_CREATE_LOG = "1" } else { Remove-Item Env:RTC_DIAG_CREATE_LOG -ErrorAction SilentlyContinue }
if ($Descalloc) { $mode += "descalloc" }
$modeStr = if ($mode.Count) { $mode -join "+" } else { "base" }

for ($i = 1; $i -le $Runs; $i++) {
  Write-Host "=== run $i/$Runs mode=$modeStr ==="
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
    "$i,,$modeStr,$freeBefore,,$exit,NO_PID,0,0,0,0,0,0,0,0,0,0,0,0,0," | Add-Content -Encoding utf8 $csv
    Write-Host "  no pid (launcher failed)"; continue
  }

  $typed = Join-Path $env:TEMP "rtc-typed-$gamePid.log"
  $g1 = GuardEvents $typed "1d52fa1"
  $g2 = GuardEvents $typed "6eb888"
  $g3 = GuardEvents $typed "555e3b1"
  $g4 = GuardEvents $typed "f2cc4b"
  $g5 = GuardEvents $typed "25a087d"
  $sentinel = CountHits $typed "target=0xffffffff00000001"
  $scatterFail = CountHits $typed "SCATTERFAIL "
  $raceOverlap = -1
  if ($ScatterRace) {
    $raceJson = Join-Path $evid "race$i.json"
    python (Join-Path $root "tools/scatter_race.py") $typed | Set-Content -Encoding utf8 $raceJson
    if ($LASTEXITCODE -eq 0) {
      $raceReport = Get-Content -Raw -Encoding utf8 $raceJson | ConvertFrom-Json
      $raceOverlap = $raceReport.total_overlap_pairs
    }
  }
  $ok = CountHits $typed "REAL CreatePlacedResource hr=0x0"
  $cm = CountHits $typed "committed state="
  $hc = CountHits $typed "HEAPCACHE hit"
  $de = CountHits $typed "DESCALLOC enter #"
  $fault = ""
  if (Test-Path $typed) {
    $txt = [System.IO.File]::ReadAllText($typed)
    $m = [regex]::Match($txt, "VEH av kind=(\S+) target=(0x[0-9a-f]+)")
    if ($m.Success) { $fault = "AV " + $m.Groups[1].Value + " " + $m.Groups[2].Value }
  }
  $wall = ""
  if (Test-Path $typed) {
    $m = [regex]::Match([System.IO.File]::ReadAllText($typed), "at=(IMG\+0x[0-9a-f]+) last_typed_call")
    if ($m.Success) { $wall = $m.Groups[1].Value }
  }
  if ($fault) { $wall = $fault }
  if (-not $wall) { $wall = "unknown" }

  "$i,$gamePid,$modeStr,$freeBefore,$freeAfter,$exit,$wall,$g1,$g2,$g3,$g4,$g5,$sentinel,$scatterFail,$raceOverlap,$ok,$cm,$hc,$de,$fault" |
    Add-Content -Encoding utf8 $csv
  Write-Host ("  RUNSUM run={0} pid={1} wall={2} gf2cc4b={3} altAV={4} sentinel={5} scatterfail={6} overlaps={7} g6eb888={8} slot85_ok={9} committed={10} free_before_mb={11}" -f `
      $i, $gamePid, $wall, $g4, $g5, $sentinel, $scatterFail, $raceOverlap, $g2, $ok, $cm, $freeBefore)
}
Write-Host "series done -> $csv"
