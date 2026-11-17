# Formatteert alle .h- en .cpp-bestanden van engine/, game/ en tests/ volgens .clang-format.
#
#   powershell -ExecutionPolicy Bypass -File tools/format.ps1          alles formatteren
#   powershell -ExecutionPolicy Bypass -File tools/format.ps1 -Check   alleen laten zien welke bestanden afwijken
#
# Gebruikt de clang-format die met Visual Studio meekomt; een eigen clang-format op het PATH mag ook.

param([switch]$Check)

$root = Resolve-Path "$PSScriptRoot/.."

function Find-ClangFormat {
    $onPath = Get-Command clang-format -ErrorAction SilentlyContinue
    if ($onPath) { return $onPath.Source }

    $vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
    if (Test-Path $vswhere) {
        foreach ($vs in (& $vswhere -prerelease -products * -property installationPath)) {
            foreach ($relative in @('Common7\IDE\VC\vcpackages\clang-format.exe', 'VC\Tools\Llvm\x64\bin\clang-format.exe')) {
                $candidate = Join-Path $vs $relative
                if (Test-Path $candidate) { return $candidate }
            }
        }
    }
    return $null
}

$clangFormat = Find-ClangFormat
if (-not $clangFormat) {
    Write-Host "clang-format niet gevonden. Installeer Visual Studio met de workload 'Desktop development with C++'." -ForegroundColor Red
    exit 1
}

$files = Get-ChildItem -Path "$root/engine", "$root/game", "$root/tests" -Recurse -Include *.h, *.cpp |
    Where-Object { $_.FullName -notmatch '\\(out|vcpkg_installed)\\' }

if ($Check) {
    $wrong = @()
    foreach ($file in $files) {
        & $clangFormat --dry-run --Werror $file.FullName 2>$null
        if ($LASTEXITCODE -ne 0) { $wrong += $file.FullName }
    }
    if ($wrong.Count -gt 0) {
        Write-Host "Niet geformatteerd:" -ForegroundColor Yellow
        $wrong | ForEach-Object { Write-Host "  $_" }
        exit 1
    }
    Write-Host "OK: alle $($files.Count) bestanden zijn geformatteerd." -ForegroundColor Green
    exit 0
}

& $clangFormat -i $files.FullName
Write-Host "$($files.Count) bestanden geformatteerd met $clangFormat" -ForegroundColor Green
