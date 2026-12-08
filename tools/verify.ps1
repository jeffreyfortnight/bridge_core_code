
param(
    [string]$Exe = "C:/unreal_project/jeff_alpha_project/game_scarlett_master.exe",
    [switch]$SkipCheck
)

$ErrorActionPreference = 'Continue'
$root = Split-Path -Parent $PSScriptRoot

function Step($name, [scriptblock]$body) {
    Write-Host "== $name" -ForegroundColor Cyan
    & $body
    if ($LASTEXITCODE -ne 0) {
        Write-Host "FAIL: $name (exit $LASTEXITCODE)" -ForegroundColor Red
        exit 1
    }
    Write-Host "PASS: $name" -ForegroundColor Green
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
Step 'cpp configure' { cmake --preset msvc-release }
Step 'cpp build' { cmake --build --preset msvc-release }
Step 'cpp test' { ctest --preset msvc-release }
Pop-Location

Step 'flag lint' { python "$root/tools/flag_lint.py" }

Write-Host "ALL PASS" -ForegroundColor Green
