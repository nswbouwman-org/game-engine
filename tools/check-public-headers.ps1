# Public headers (engine/include) do not include an external library.
# SFML, Box2D, libtcod, nlohmann-json and Catch2 belong in engine/src or in tests.
# Usage: powershell -File tools/check-public-headers.ps1   (also runs in GitHub Actions)

$ErrorActionPreference = 'Stop'

$engineInclude = Join-Path $PSScriptRoot '../engine/include'

if (-not (Test-Path -LiteralPath $engineInclude -PathType Container)) {
    Write-Host "engine/include not found." -ForegroundColor Red
    exit 1
}

$includeRegex = [regex]'^\s*#\s*include\s*[<"](SFML|box2d|libtcod|nlohmann|catch2)([/>"])'
$violations = @()

$files = Get-ChildItem -Path $engineInclude -Recurse -File |
    Where-Object { $_.Extension -in '.h', '.hh', '.hpp', '.cpp', '.cxx', '.cc' }

foreach ($file in $files) {
    $lineNumber = 0
    foreach ($line in [System.IO.File]::ReadLines($file.FullName)) {
        $lineNumber++
        $match = $includeRegex.Match($line)
        if ($match.Success) {
            $violations += [pscustomobject]@{
                Path = $file.FullName
                Line = $lineNumber
                Text = $line.Trim()
            }
        }
    }
}

if ($violations.Count -gt 0) {
    Write-Host "Library include in the public API (engine/include):" -ForegroundColor Red
    foreach ($hit in $violations) {
        Write-Host "  $($hit.Path):$($hit.Line)  $($hit.Text)"
    }
    Write-Host "Public headers do not include SFML, Box2D, libtcod, nlohmann-json or Catch2 (see docs/ARCHITECTURE.md)."
    exit 1
}

Write-Host "OK: engine/include does not include external libraries." -ForegroundColor Green
