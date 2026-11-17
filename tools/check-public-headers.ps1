# Controleert de belangrijkste regel van de architectuur:
# - de publieke API (engine/include) includeert nooit een library-header;
# - de game (game/src) gebruikt alleen de engine, nooit direct een library.
# Gebruik: powershell -File tools/check-public-headers.ps1   (draait ook in GitHub Actions)

$pattern = '#\s*include\s*[<"](SFML|box2d|libtcod|nlohmann)'
$folders = @("$PSScriptRoot/../engine/include", "$PSScriptRoot/../game/src")

$hits = Get-ChildItem -Path $folders -Recurse -Include *.h, *.cpp |
    Select-String -Pattern $pattern

if ($hits) {
    Write-Host "Library-include gevonden buiten engine/src:" -ForegroundColor Red
    $hits | ForEach-Object { Write-Host "  $($_.Path):$($_.LineNumber)  $($_.Line.Trim())" }
    Write-Host "Libraries horen alleen in engine/src (zie docs/ARCHITECTUUR.md)."
    exit 1
}

Write-Host "OK: engine/include en game/src bevatten geen library-includes." -ForegroundColor Green
