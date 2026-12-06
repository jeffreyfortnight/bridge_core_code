# P-0027 diagnostics (opt-in via -Audit):
param([switch]$Audit, [switch]$Oneshot, [int]$Frames = 960, [switch]$NoBridge)
$ErrorActionPreference = 'Continue'
$env:RTC_FRAMEPACE_X = '1'
$env:RTC_GFX_DEVICE = 'real'
$env:RTC_GFX_VM = 'precedent'
$env:RTC_CRED_FACTORY = 'object'
$env:RTC_DEV_SLOT85_IMPL = '1'
$env:RTC_SLOT85_HEAP = 'section'
$env:RTC_SLOT85_LAYOUT = 'swizzle'
$env:RTC_SLOT85_MSAA = 'committed'
$env:RTC_PHYS_MAP_ALIGN = 'reservation'
$env:RTC_DEV_ALLOC2 = '1'
$env:RTC_DESC_HEAP_ABI = '1'
$env:RTC_DESC_HEAP_SKIP_ASSERT = '1'
$env:RTC_SLOT25_ARGS = '1'
$env:RTC_DEV_COMMITTED3 = '1'
$env:RTC_SPAN_SKIP_ASSERT = '1'
$env:RTC_DIAG_CPP_THROW = '1'
$env:RTC_DEV_COMPUTE_PSO = '1'
$env:RTC_DEV_COMPUTE_PSO_SUBSTITUTE = '0x9568'
$env:RTC_DEV_CMDSIG_XLAT = '1'
$env:RTC_DEV_PAGE_POOL = '1'
$env:RTC_DEV_SAMPLER_UNBOUNDED = '1'
$env:RTC_PROXY_FWD_GFX_X_D3D12SERIALIZEVERSIONEDROOTSIGNATURE = '1'
$env:RTC_DIAG_ROOT_SIG = '1'
$env:RTC_DEV_CBV_RAW = '1'
$env:RTC_TEX_COMPUTER = 'linear'
$env:RTC_MAP_PLACEHOLDER = 'late'
$env:RTC_APU = '2'
# P-0027 diagnostics:
if ($Audit) { $env:RTC_VT_AUDIT = '1' }
# P-0030: XApu command->result pipeline (dry decode = silence).
$env:RTC_APU_XAPU_PIPELINE = '1'
# P-0031: ACP->XApu bridge (SubmitCommand owes a result; XApuConnect flushes it).
$env:RTC_APU_ACP_XAPU_BRIDGE = if ($NoBridge) { '0' } else { '1' }
$env:RTC_APU_BRIDGE_FRAMES = "$Frames"
# P-0032: per-thread one-shot latch + thrown-object context at the int3 (default OFF).
if ($Oneshot) { $env:RTC_DIAG_APU_ONESHOT = '1' }
$root = Split-Path -Parent $PSScriptRoot
& "$root/rtc/target/x86_64-pc-windows-msvc/release/rtc-launcher.exe" "$root/rtc/config/layer.toml"
Write-Host "launcher exit: $LASTEXITCODE"