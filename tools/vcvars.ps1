# Imports the MSVC x64 developer environment (cl/ml64/link/include/lib) into the
# current PowerShell process. The Ninja generator has no toolchain discovery of
# its own, so every C++ build starts here. Dot-source: . tools/vcvars.ps1
#
# S7: set the paths directly instead of vcvars64.bat. The batch file calls
# reg.exe, which a locked-down runner may block; the process then inherits a
# half-initialized INCLUDE and cl.exe fails with "stddef.h: No such file".
$ErrorActionPreference = 'Stop'
$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
if (-not (Test-Path $vswhere)) { throw 'vswhere.exe not found: Visual Studio Build Tools are missing' }
$vs = & $vswhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
if (-not $vs) { throw 'MSVC x64 build tools not found (vswhere)' }

$vc = Get-ChildItem -Directory (Join-Path $vs 'VC\Tools\MSVC') |
    Where-Object { $_.Name -match '^\d+\.\d+\.\d+$' } |
    Sort-Object Name -Descending | Select-Object -First 1
if (-not $vc) { throw "No MSVC toolset under $vs\VC\Tools\MSVC" }
$vcRoot = $vc.FullName

$sdkRoot = Join-Path ${env:ProgramFiles(x86)} 'Windows Kits\10'
$sdkVer = Get-ChildItem -Directory (Join-Path $sdkRoot 'Include') |
    Where-Object { $_.Name -match '^\d+\.\d+\.\d+\.\d+$' } |
    Sort-Object Name -Descending | Select-Object -First 1
if (-not $sdkVer) { throw "No Windows SDK under $sdkRoot\Include" }
$ver = $sdkVer.Name

$include = @(
    (Join-Path $vcRoot 'include'),
    (Join-Path $sdkRoot "Include\$ver\um"),
    (Join-Path $sdkRoot "Include\$ver\shared"),
    (Join-Path $sdkRoot "Include\$ver\ucrt"),
    (Join-Path $sdkRoot "Include\$ver\winrt"),
    (Join-Path $sdkRoot "Include\$ver\cppwinrt")
)
$lib = @(
    (Join-Path $vcRoot 'lib\x64'),
    (Join-Path $sdkRoot "Lib\$ver\um\x64"),
    (Join-Path $sdkRoot "Lib\$ver\ucrt\x64")
)
foreach ($p in $include + $lib) {
    if (-not (Test-Path $p)) { throw "MSVC environment path is missing: $p" }
}
$env:INCLUDE = (($include + @($env:INCLUDE)) | Where-Object { $_ } | Select-Object -Unique) -join ';'
$env:LIB = (($lib + @($env:LIB)) | Where-Object { $_ } | Select-Object -Unique) -join ';'
$env:VCToolsInstallDir = "$vcRoot\"
$env:WindowsSdkDir = "$sdkRoot\"
$env:WindowsSdkVersion = "$ver\"
$bin = Join-Path $vcRoot 'bin\Hostx64\x64'
$env:PATH = (@($bin, (Join-Path $sdkRoot "Bin\$ver\x64"), $env:PATH) | Where-Object { $_ }) -join ';'

