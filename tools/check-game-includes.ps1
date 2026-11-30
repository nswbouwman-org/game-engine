# The game may include only:
# - a C++ standard library header
# - the engine public API (<engine/...>)
# - a header of its own, under game/src
# Any other include is an external library and fails the check.
# Usage: powershell -File tools/check-game-includes.ps1   (also runs in GitHub Actions)

$ErrorActionPreference = 'Stop'

$gameSrc = Join-Path $PSScriptRoot '../game/src'
$engineInclude = Join-Path $PSScriptRoot '../engine/include'

if (-not (Test-Path -LiteralPath $gameSrc -PathType Container)) {
    Write-Host "game/src not found." -ForegroundColor Red
    exit 1
}

$stdHeaders = [System.Collections.Generic.HashSet[string]]::new(
    [string[]]@(
        # C++ standard library
        'algorithm', 'any', 'array', 'atomic', 'barrier', 'bit', 'bitset', 'charconv', 'chrono',
        'codecvt', 'compare', 'complex', 'concepts', 'condition_variable', 'coroutine', 'deque',
        'exception', 'execution', 'expected', 'filesystem', 'flat_map', 'flat_set', 'format',
        'forward_list', 'fstream', 'functional', 'future', 'generator', 'initializer_list',
        'iomanip', 'ios', 'iosfwd', 'iostream', 'istream', 'iterator', 'latch', 'limits', 'list',
        'locale', 'map', 'mdspan', 'memory', 'memory_resource', 'mutex', 'new', 'numbers',
        'numeric', 'optional', 'ostream', 'print', 'queue', 'random', 'ranges', 'ratio', 'regex',
        'scoped_allocator', 'semaphore', 'set', 'shared_mutex', 'source_location', 'span',
        'spanstream', 'sstream', 'stack', 'stacktrace', 'stdexcept', 'stdfloat', 'stop_token',
        'streambuf', 'string', 'string_view', 'strstream', 'syncstream', 'system_error', 'thread',
        'tuple', 'type_traits', 'typeindex', 'typeinfo', 'unordered_map', 'unordered_set',
        'utility', 'valarray', 'variant', 'vector', 'version',
        # C library, as provided by C++
        'cassert', 'cctype', 'cerrno', 'cfenv', 'cfloat', 'cinttypes', 'ciso646', 'climits',
        'clocale', 'cmath', 'csetjmp', 'csignal', 'cstdarg', 'cstdbool', 'cstddef', 'cstdint',
        'cstdio', 'cstdlib', 'cstring', 'ctime', 'cuchar', 'cwchar', 'cwctype',
        'assert.h', 'ctype.h', 'errno.h', 'fenv.h', 'float.h', 'inttypes.h', 'iso646.h',
        'limits.h', 'locale.h', 'math.h', 'setjmp.h', 'signal.h', 'stdarg.h', 'stdbool.h',
        'stddef.h', 'stdint.h', 'stdio.h', 'stdlib.h', 'string.h', 'time.h', 'uchar.h',
        'wchar.h', 'wctype.h'
    ),
    [System.StringComparer]::OrdinalIgnoreCase
)

function Join-Include([string]$root, [string]$relative) {
    $path = $root
    foreach ($part in ($relative -split '[\\/]')) {
        if ($part) {
            $path = Join-Path $path $part
        }
    }
    return $path
}

function Test-IsUnder([string]$child, [string]$parent) {
    $childFull = [System.IO.Path]::GetFullPath($child)
    $parentFull = [System.IO.Path]::GetFullPath($parent)
    $separator = [System.IO.Path]::DirectorySeparatorChar
    if (-not $parentFull.EndsWith($separator)) {
        $parentFull += $separator
    }
    return $childFull.StartsWith($parentFull, [System.StringComparison]::OrdinalIgnoreCase)
}

$includeRegex = [regex]'^\s*#\s*include\s*([<"])([^>"]+)[>"]'
$violations = @()

$files = Get-ChildItem -Path $gameSrc -Recurse -File |
    Where-Object { $_.Extension -in '.h', '.hh', '.hpp', '.cpp', '.cxx', '.cc' }

foreach ($file in $files) {
    $lineNumber = 0
    foreach ($line in [System.IO.File]::ReadLines($file.FullName)) {
        $lineNumber++
        $match = $includeRegex.Match($line)
        if (-not $match.Success) {
            continue
        }

        $kind = $match.Groups[1].Value
        $header = ($match.Groups[2].Value -replace '\\', '/').Trim()
        $allowed = $false

        if ($kind -eq '<') {
            if ($header -match '^engine/.+' -and $header -notmatch '(^|/)\.\.(/|$)') {
                $engineHeader = Join-Include $engineInclude $header
                $allowed = Test-Path -LiteralPath $engineHeader -PathType Leaf
            }
            elseif ($header -notmatch '[\\/]' -and $stdHeaders.Contains($header)) {
                $allowed = $true
            }
        }
        else {
            $fromDir = Split-Path -Parent $file.FullName
            $besideFile = Join-Include $fromDir $header
            $resolved = $null
            if (Test-Path -LiteralPath $besideFile -PathType Leaf) {
                $resolved = $besideFile
            }
            else {
                $fromIncludePath = Join-Include $gameSrc $header
                if (Test-Path -LiteralPath $fromIncludePath -PathType Leaf) {
                    $resolved = $fromIncludePath
                }
            }
            $allowed = $null -ne $resolved -and (Test-IsUnder $resolved $gameSrc)
        }

        if (-not $allowed) {
            $violations += [pscustomobject]@{
                Path = $file.FullName
                Line = $lineNumber
                Text = $line.Trim()
            }
        }
    }
}

if ($violations.Count -gt 0) {
    Write-Host "External include in game/src:" -ForegroundColor Red
    foreach ($hit in $violations) {
        Write-Host "  $($hit.Path):$($hit.Line)  $($hit.Text)"
    }
    Write-Host "The game may include only the C++ standard library, <engine/...>, and its own headers (see docs/ARCHITECTURE.md)."
    exit 1
}

Write-Host "OK: game/src includes only the C++ standard library, the engine, and its own headers." -ForegroundColor Green
