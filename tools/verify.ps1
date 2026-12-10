
param(
    [string]$Exe = "C:/unreal_project/jeff_alpha_project/game_scarlett_master.exe",
    [switch]$SkipCheck,
    # CI runners are not guaranteed to have AVX2; the owner's Zen4 does. AGENTS §6: keep it a
    # CMake option, never a global flag, and let the gate prove both paths.
    [switch]$NoAvx2
)

$ErrorActionPreference = 'Continue'
$root = Split-Path -Parent $PSScriptRoot

# AGENTS 5a: the committed gate log is the verdict (step lines), not the compiler chatter.
# The full transcript goes wherever the caller redirects stdout; this file stays small.
$gateLog = Join-Path $root 'docs/evidence/gate/verify.log'
$gateLines = New-Object System.Collections.Generic.List[string]

function Step($name, [scriptblock]$body) {
    Write-Host "== $name" -ForegroundColor Cyan
    $gateLines.Add("== $name")
    & $body
    if ($LASTEXITCODE -ne 0) {
        Write-Host "FAIL: $name (exit $LASTEXITCODE)" -ForegroundColor Red
        $gateLines.Add("FAIL: $name (exit $LASTEXITCODE)")
        New-Item -ItemType Directory -Force -Path (Split-Path -Parent $gateLog) | Out-Null
        $gateLines | Set-Content -Encoding utf8 $gateLog
        exit 1
    }
    Write-Host "PASS: $name" -ForegroundColor Green
    $gateLines.Add("PASS: $name")
}

Push-Location "$root/rtc"
Step 'rtc build' { cargo build --release --locked }
Step 'rtc test' { cargo test --release --locked }
Pop-Location

Push-Location "$root/proxy"
$env:RTC_PROXY_MODULE = 'alloc_shim'
Step 'proxy test (alloc_shim)' { cargo test -p rtc-proxy --release --locked }
$env:RTC_PROXY_MODULE = 'gfx_x'
Step 'proxy test (gfx_x)' { cargo test -p rtc-proxy --release --locked }
$env:RTC_PROXY_MODULE = 'gfx_extra'
Step 'proxy test (gfx_extra)' { cargo test -p rtc-proxy --release --locked }
$env:RTC_PROXY_MODULE = 'apu_x'
Step 'proxy test (apu_x)' { cargo test -p rtc-proxy --release --locked }
$env:RTC_PROXY_MODULE = 'audio_x'
Step 'proxy test (audio_x)' { cargo test -p rtc-proxy --release --locked }
$env:RTC_PROXY_MODULE = 'chad_x'
Step 'proxy test (chad_x)' { cargo test -p rtc-proxy --release --locked }
$env:RTC_PROXY_MODULE = 'cred_x'
Step 'proxy test (cred_x)' { cargo test -p rtc-proxy --release --locked }
Remove-Item Env:RTC_PROXY_MODULE
Step 'proxy build' { cargo run --release -p rtc-proxy-build -- build --out ../proxy-out }
# rtc-pso-probe is not in default-members, so without this step it rots silently.
Step 'proxy pso-probe build' { cargo build --release --locked -p rtc-pso-probe }
if (-not $SkipCheck) {
    Step 'proxy check' { cargo run --release -p rtc-proxy-build -- check --exe $Exe }
} else {
    Write-Host "SKIP: proxy check (-SkipCheck)" -ForegroundColor Yellow
}
Pop-Location

# C++ migration track (R0..). Additive until R4 flips the production default:
# the Rust steps above stay the production gate while the oracle is frozen.
. "$PSScriptRoot\vcvars.ps1"
Push-Location $root
Step 'cpp configure' { cmake --preset msvc-release $(if ($NoAvx2) { '-DBRIDGE_ENABLE_AVX2=OFF' }) }
Step 'cpp build' { cmake --build --preset msvc-release }
Step 'cpp test' { ctest --preset msvc-release }
Pop-Location

Step 'device table map' { python "$root/tools/table_map.py" --gate }
Step 'doc lint' { python "$root/tools/doc_lint.py" }
Step 'flag lint' { python "$root/tools/flag_lint.py" }

$gateLines.Add("ALL PASS")
New-Item -ItemType Directory -Force -Path (Split-Path -Parent $gateLog) | Out-Null
$gateLines | Set-Content -Encoding utf8 $gateLog
Write-Host "ALL PASS" -ForegroundColor Green
