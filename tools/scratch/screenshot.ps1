# J9h: capture the primary monitor to a PNG (honest E1k proof needs a real
# main-menu screenshot; a blank/white screen does not count).
# Usage: powershell -NoProfile -File tools/scratch/screenshot.ps1 -Out <path.png>
param([string]$Out = "docs/evidence/menu-shot.png")
Add-Type -AssemblyName System.Windows.Forms
Add-Type -AssemblyName System.Drawing
$b = [System.Windows.Forms.SystemInformation]::VirtualScreen
$bmp = New-Object System.Drawing.Bitmap $b.Width, $b.Height
$g = [System.Drawing.Graphics]::FromImage($bmp)
$g.CopyFromScreen($b.X, $b.Y, 0, 0, $bmp.Size)
$dir = Split-Path -Parent $Out
if ($dir) { New-Item -ItemType Directory -Force $dir | Out-Null }
$bmp.Save((Resolve-Path -LiteralPath $dir -ErrorAction SilentlyContinue | ForEach-Object { Join-Path $_ ([IO.Path]::GetFileName($Out)) }), [System.Drawing.Imaging.ImageFormat]::Png)
if (-not (Test-Path $Out)) { $bmp.Save($Out, [System.Drawing.Imaging.ImageFormat]::Png) }
$g.Dispose(); $bmp.Dispose()
Write-Host "saved $Out"
