# J9h: poke input into the foreground window (menu navigation after E1k).
# Usage: powershell -NoProfile -File tools/scratch/poke_input.ps1 -Keys "enter" -Count 1
param([string]$Keys = "enter", [int]$Count = 1, [int]$DelayMs = 800)
Add-Type -AssemblyName System.Windows.Forms
for ($i = 0; $i -lt $Count; $i++) {
    [System.Windows.Forms.SendKeys]::SendWait($Keys)
    Start-Sleep -Milliseconds $DelayMs
}
Write-Host "sent $Keys x$Count"
