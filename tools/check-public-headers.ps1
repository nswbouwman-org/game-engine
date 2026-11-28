# Checks the main architecture rule:
# - the public API (engine/include) never includes a library header;
# - the game (game/src) uses only the engine, never a library directly.
# Usage: powershell -File tools/check-public-headers.ps1   (also runs in GitHub Actions)

$pattern = '#\s*include\s*[<"](SFML|box2d|libtcod|nlohmann)'
$folders = @("$PSScriptRoot/../engine/include", "$PSScriptRoot/../game/src")

$hits = Get-ChildItem -Path $folders -Recurse -Include *.h, *.cpp |
    Select-String -Pattern $pattern

if ($hits) {
    Write-Host "Library include found outside engine/src:" -ForegroundColor Red
    $hits | ForEach-Object { Write-Host "  $($_.Path):$($_.LineNumber)  $($_.Line.Trim())" }
    Write-Host "Libraries belong only in engine/src (see docs/ARCHITECTURE.md)."
    exit 1
}

Write-Host "OK: engine/include and game/src contain no library includes." -ForegroundColor Green