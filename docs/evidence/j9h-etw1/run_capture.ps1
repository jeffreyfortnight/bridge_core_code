# ETW capture for the post-J9g 0x887A0001 flip — run from an ELEVATED PowerShell.
# Owner action item (2026-12-09): the agent shell is not elevated, and ETW
# session creation requires admin. Provider GUIDs + keywords verified by
# external research 2026-12-09 (logman query providers on this PC):
#   {5D8087DD-3A9B-4F56-90DF-49196CDC4F11} = Microsoft-Windows-Direct3D12
#   {CA11C036-0102-4A2D-A6AD-F03CFED5D3C9} = Microsoft-Windows-DXGI
# There is NO removal-reason ETW event in either provider: ETW proves TIMING
# (Heap IDs 72-74, CommandQueue 47-49, BackgroundWork 132-134 clusters vs the
# latch ~625 ms after the burst), not the invalid call itself.
# Steps:
#   1. Elevated PS:  Set-Location C:\unreal_project\bridge_core_2
#   2. Start capture, then in a second shell run one bounded run to the wall,
#      then stop + convert:
#        .\docs\evidence\j9h-etw1\run_capture.ps1 -Start
#        powershell -NoProfile -File tools/scratch/bounded_run.ps1 -Tag j9h-etwrun -DiagPcRing -DiagDevWatch -PollMs 1
#        .\docs\evidence\j9h-etw1\run_capture.ps1 -Stop
#   3. Hand game.etl / game.csv back for analysis.
# Flags 0x487 = Names|Devices|Resources|ObjectLifetime|APIs (level 5 Verbose
# for PerfTiming API events). DRED (ID 145) has an empty keyword field and may
# be missed under filtered sessions; use -Unfiltered for a decisive capture
# (accept the volume for one ~60 s run).
param([switch]$Start, [switch]$Stop, [switch]$Unfiltered)
$ErrorActionPreference = 'Continue'
try { Start-Transcript -Path (Join-Path $PSScriptRoot 'capture.log') -Force | Out-Null } catch {}
$etl = Join-Path $PSScriptRoot 'game.etl'
$csv = Join-Path $PSScriptRoot 'game.csv'
if ($Start) {
    logman stop BridgeETW -ets 2>$null
    # NOTE: this logman build rejects multiple -p clauses (E_INVALIDARG);
    # use a -pf provider file instead (syntax-verified locally 2026-12-09).
    $pf = Join-Path $PSScriptRoot 'providers.txt'
    if ($Unfiltered) {
        "Microsoft-Windows-Direct3D12 0 5`r`nMicrosoft-Windows-DXGI 0 0`r`nMicrosoft-Windows-DxgKrnl 0 5" | Set-Content -Path $pf -Encoding ascii
    } else {
        "Microsoft-Windows-Direct3D12 0x48f 5`r`nMicrosoft-Windows-DXGI 0x7 0`r`nMicrosoft-Windows-DxgKrnl 0x1f 5" | Set-Content -Path $pf -Encoding ascii
    }
    logman create trace BridgeETW -pf $pf -o $etl -ets -nb 16 256
    Write-Host "create exit=$LASTEXITCODE"
    logman query BridgeETW -ets
    Write-Host "query exit=$LASTEXITCODE"
    Write-Host "capture started -> $etl"
}
if ($Stop) {
    logman stop BridgeETW -ets
    tracerpt $etl -o $csv -of CSV
    Write-Host "trace written -> $csv"
}
try { Stop-Transcript | Out-Null } catch {}
