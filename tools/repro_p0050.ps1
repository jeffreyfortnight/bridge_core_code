# P-0050 one-run reproducer: base production stack plus optional XG slot trace.
# Assignments only (no Remove-Item), so no env var can be missing on a second pass.
param(
  [int]$Runs = 1,
  [string]$Tag = "p-0050-diag",
  [switch]$Trace,
  [switch]$XgFull,
  [switch]$XgMixed
)
$ErrorActionPreference = "Continue"
$root = Split-Path -Parent $PSScriptRoot
$evid = Join-Path $root "docs/evidence/$Tag"
New-Item -ItemType Directory -Force -Path $evid | Out-Null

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
$env:RTC_SLOT85_HEAP_CACHE = "1"; $env:RTC_XG_COMPUTER = if ($XgFull) { "full" } else { "tiling" }
$env:RTC_XG_TILING_EXACT = "0"; $env:RTC_XMEM_SCATTER_LOCK = "0"; $env:RTC_DIAG_SCATTER_RACE = "0"
$env:RTC_XMEM_SCATTER_MIXED = if ($XgMixed) { "1" } else { "0" }
$env:RTC_DIAG_CREATE_LOG = "0"; $env:RTC_DESC_HEAP_CONSOLE = "0"; $env:RTC_POOL_COMMIT = "0"
$env:RTC_APU_SKIP_ASSERT = "0"; $env:RTC_DIAG_APU_ONESHOT = "0"; $env:RTC_DIAG_HASH_TRACE = "0"
$env:RTC_DIAG_XG_TRACE = if ($Trace) { "1" } else { "0" }
$env:RTC_PREFLIGHT_COMMIT_MB = "8192"; $env:RTC_RUN_TIMEOUT_S = "240"

$csv = Join-Path $evid "commit.csv"
"run,pid,mode,exit_code,wall,hash,f2cc4b,1d52fa1,555e3b1,6eb888,344196,56b69,sentinel,placed,committed,scatter_ok,firsttick,pagenum_unaligned,xg_poison" | Set-Content -Encoding utf8 $csv
$launcher = Join-Path $root "rtc/target/x86_64-pc-windows-msvc/release/rtc-launcher.exe"
$cfg = Join-Path $root "rtc/config/layer.toml"
$mode = if ($XgFull -and $XgMixed) { "full+mixed" } elseif ($XgFull) { "full" } elseif ($Trace) { "trace" } else { "production" }

for ($i = 1; $i -le $Runs; $i++) {
  Write-Host "=== run $i/$Runs mode=$mode ==="
  $out = & $launcher $cfg 2>&1 | ForEach-Object { $_.ToString() }
  $out | Set-Content -Encoding utf8 (Join-Path $evid "run$i.launcher.log")
  $m = [regex]::Match(($out -join "`n"), "target pid (\d+)")
  $pid_ = if ($m.Success) { $m.Groups[1].Value } else { "" }
  $typed = Join-Path $env:TEMP "rtc-typed-$pid_.log"
  $poison = 0; $wall = "unknown"; $placed = 0; $committed = 0; $scatterOk = 0
  $firsttick = 0; $unaligned = 0
  $keys = @{ "51fbd71" = @{}; "f2cc4b" = @{}; "1d52fa1" = @{}; "555e3b1" = @{}; "6eb888" = @{}; "344196" = @{}; "56b69" = @{} }
  if (Test-Path $typed) {
    foreach ($line in [System.IO.File]::ReadLines($typed)) {
      if ($line.StartsWith("XG_POISON ")) { $poison++ }
      if ($line.Contains("REAL CreatePlacedResource hr=0x0")) { $placed++ }
      if ($line.Contains("committed state=")) { $committed++ }
      if ($line.StartsWith("CALL typed XMemMapPhysicalPagesScatter") -and $line.Contains("ret=1 gle=0")) { $scatterOk++ }
      if ($line.Contains("E1K firsttick")) { $firsttick++ }
      $p = [regex]::Match($line, "PAGENUM .*unaligned=(\d+)")
      if ($p.Success) { $unaligned = [Math]::Max($unaligned, [int]$p.Groups[1].Value) }
      foreach ($rva in $keys.Keys) {
        if ($line.Contains("at=IMG+0x$rva")) {
          $k = [regex]::Match($line, "key=(0x[0-9a-f]+)")
          $tag = if ($k.Success) { $k.Groups[1].Value } else { $line }
          $keys[$rva][$tag] = 1
        }
      }
      $w = [regex]::Match($line, "at=(IMG\+0x[0-9a-f]+) last_typed_call")
      if ($w.Success) { $wall = $w.Groups[1].Value }
    }
  }
  $sentinel = 0
  if (Test-Path $typed) {
    $sentinel = @([System.IO.File]::ReadLines($typed) | Where-Object { $_.Contains("target=0xffffffff00000001") }).Count
  }
  $vals = @($i, $pid_, $mode, $LASTEXITCODE, $wall)
  foreach ($rva in @("51fbd71", "f2cc4b", "1d52fa1", "555e3b1", "6eb888", "344196", "56b69")) { $vals += $keys[$rva].Count }
  $vals += @($sentinel, $placed, $committed, $scatterOk, $firsttick, $unaligned, $poison)
  ($vals -join ",") | Add-Content -Encoding utf8 $csv
  Write-Host ("  RUNSUM run={0} pid={1} wall={2} hash={3} f2cc4b={4} sentinel={5} scatter_ok={6} placed={7} committed={8} pagenum_unaligned={9}" -f `
    $i, $pid_, $wall, $keys["51fbd71"].Count, $keys["f2cc4b"].Count, $sentinel, $scatterOk, $placed, $committed, $unaligned)
}
Write-Host "series done -> $csv"
