# ETW capture for the post-J9g 0x887A0001 flip — run from an ELEVATED PowerShell.
# Owner action item (2026-12-09): the agent shell is not elevated, and ETW
# session creation requires admin. Steps:
#   1. Elevated PS:  Set-Location C:\unreal_project\bridge_core_2
#   2. Start capture (this script's -Start switch), then in a second shell run
#      one bounded run to the wall, then stop + convert:
#        .\docs\evidence\j9h-etw1\run_capture.ps1 -Start
#        powershell -NoProfile -File tools/scratch/bounded_run.ps1 -Tag j9h-etwrun -DiagPcRing -DiagDevWatch -PollMs 1
#        .\docs\evidence\j9h-etw1\run_capture.ps1 -Stop
#   3. Hand the .etl / game.csv back for analysis (Direct3D12 + DXGI events
#      around the DEVLOST timestamp; look for Create*/Report*/DRED events).
param([switch]$Start, [switch]$Stop)
$ErrorActionPreference = 'Continue'
$etl = Join-Path $PSScriptRoot 'game.etl'
$csv = Join-Path $PSScriptRoot 'game.csv'
if ($Start) {
    logman stop BridgeETW -ets 2>$null
    logman create trace BridgeETW `
        -p "{5d8087dd-3a9b-4f56-90df-49196cdc4f11}" 0x3fff 4 `
        -p "{ca11c036-0102-4a2d-a6ad-f03cfed5d3c9}" 0xf 4 `
        -o $etl -ets -nb 16 256
    Write-Host "capture started -> $etl"
}
if ($Stop) {
    logman stop BridgeETW -ets
    tracerpt $etl -o $csv -of CSV
    Write-Host "trace written -> $csv"
}
