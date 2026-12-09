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
$etl = Join-Path $PSScriptRoot 'game.etl'
$csv = Join-Path $PSScriptRoot 'game.csv'
if ($Start) {
    logman stop BridgeETW -ets 2>$null
    if ($Unfiltered) {
        logman create trace BridgeETW `
            -p "{5d8087dd-3a9b-4f56-90df-49196cdc4f11}" 0 5 `
            -p "{ca11c036-0102-4a2d-a6ad-f03cfed5d3c9}" 0 0 `
            -p "{802ec45a-1e99-4b83-9920-87c98277ba9d}" 0 5 `
            -o $etl -ets -nb 16 256
    } else {
        logman create trace BridgeETW `
            -p "{5d8087dd-3a9b-4f56-90df-49196cdc4f11}" 0x487 5 `
            -p "{ca11c036-0102-4a2d-a6ad-f03cfed5d3c9}" 0x7 0 `
            -p "{802ec45a-1e99-4b83-9920-87c98277ba9d}" 0x1f 5 `
            -o $etl -ets -nb 16 256
    }
    Write-Host "capture started -> $etl"
}
if ($Stop) {
    logman stop BridgeETW -ets
    tracerpt $etl -o $csv -of CSV
    Write-Host "trace written -> $csv"
}
