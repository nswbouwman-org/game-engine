# Packs the Release game into a zip that runs without Visual Studio.
# The exe, its DLLs, the Visual C++ runtime, and assets/ sit next to each other.

param(
    [string]$OutputDir = (Join-Path $PSScriptRoot "..\out\x64\Release"),
    [string]$ZipPath = (Join-Path $PSScriptRoot "..\game-release.zip")
)

$ErrorActionPreference = "Stop"

$OutputDir = (Resolve-Path $OutputDir).Path
$gameExe = Join-Path $OutputDir "Dungeon Fawler.exe"
if (-not (Test-Path $gameExe)) {
    throw "Release game not found: $gameExe"
}

$vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
$vs = & $vswhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
$crt = Get-ChildItem "$vs\VC\Redist\MSVC" -Recurse -Filter "VCRUNTIME140.dll" |
    Where-Object { $_.FullName -match '\\x64\\Microsoft\.VC.*\.CRT\\' } |
    Sort-Object FullName -Descending |
    Select-Object -First 1
if (-not $crt) {
    throw "Visual C++ runtime not found under $vs"
}

$stage = Join-Path ([System.IO.Path]::GetTempPath()) ("game-release-" + [guid]::NewGuid().ToString("N"))
New-Item -ItemType Directory -Path $stage | Out-Null
try {
    Copy-Item $gameExe $stage
    Get-ChildItem $OutputDir -Filter "*.dll" | Copy-Item -Destination $stage
    foreach ($name in @("MSVCP140.dll", "VCRUNTIME140.dll", "VCRUNTIME140_1.dll")) {
        $destination = Join-Path $stage $name
        if (-not (Test-Path $destination)) {
            Copy-Item (Join-Path $crt.DirectoryName $name) $destination
        }
    }

    $assets = Join-Path $OutputDir "assets"
    Get-ChildItem $assets -Recurse -File | Where-Object { $_.Name -ne ".gitkeep" } | ForEach-Object {
        $relative = $_.FullName.Substring($assets.Length + 1)
        $target = Join-Path (Join-Path $stage "assets") $relative
        New-Item -ItemType Directory -Force -Path (Split-Path $target) | Out-Null
        Copy-Item $_.FullName $target
    }

    if (Test-Path $ZipPath) {
        Remove-Item $ZipPath -Force
    }
    Add-Type -AssemblyName System.IO.Compression.FileSystem
    [System.IO.Compression.ZipFile]::CreateFromDirectory($stage, $ZipPath)
}
finally {
    Remove-Item $stage -Recurse -Force
}

Write-Output $ZipPath
