$root = Split-Path -Parent $PSScriptRoot
$spriteDir = Join-Path $root "game\assets\sprites"
$audioDir = Join-Path $root "game\assets\audio"
New-Item -ItemType Directory -Force -Path $spriteDir, $audioDir | Out-Null

function New-Canvas([int]$Width, [int]$Height) {
    $bytes = New-Object byte[] ($Width * $Height * 3)
    for ($i = 0; $i -lt $bytes.Length; $i += 3) {
        $bytes[$i] = 255
        $bytes[$i + 1] = 0
        $bytes[$i + 2] = 255
    }
    return ,$bytes
}

function Set-Pixel($Canvas, [int]$Width, [int]$X, [int]$Y, [int]$R, [int]$G, [int]$B) {
    if ($X -lt 0 -or $Y -lt 0) { return }
    $index = ($Y * $Width + $X) * 3
    if ($index -lt 0 -or $index + 2 -ge $Canvas.Length) { return }
    $Canvas[$index] = [byte]$R
    $Canvas[$index + 1] = [byte]$G
    $Canvas[$index + 2] = [byte]$B
}

function Fill-Ellipse($Canvas, [int]$Width, [int]$Height, [int]$Cx, [int]$Cy, [int]$Rx, [int]$Ry, [int]$R, [int]$G, [int]$B) {
    for ($y = 0; $y -lt $Height; $y++) {
        for ($x = 0; $x -lt $Width; $x++) {
            $nx = ($x - $Cx) / [double]$Rx
            $ny = ($y - $Cy) / [double]$Ry
            if (($nx * $nx + $ny * $ny) -le 1.0) {
                Set-Pixel $Canvas $Width $x $y $R $G $B
            }
        }
    }
}

function Fill-Rect($Canvas, [int]$Width, [int]$X, [int]$Y, [int]$W, [int]$H, [int]$R, [int]$G, [int]$B) {
    for ($py = $Y; $py -lt ($Y + $H); $py++) {
        for ($px = $X; $px -lt ($X + $W); $px++) {
            Set-Pixel $Canvas $Width $px $py $R $G $B
        }
    }
}

function Save-Bmp([string]$Path, [int]$Width, [int]$Height, [byte[]]$Rgb) {
    $stride = ((3 * $Width + 3) -band -bnot 3)
    $pixelSize = $stride * $Height
    $stream = [System.IO.File]::Create($Path)
    $writer = New-Object System.IO.BinaryWriter($stream)
    $writer.Write([byte]66)
    $writer.Write([byte]77)
    $writer.Write([int32](54 + $pixelSize))
    $writer.Write([int16]0)
    $writer.Write([int16]0)
    $writer.Write([int32]54)
    $writer.Write([int32]40)
    $writer.Write([int32]$Width)
    $writer.Write([int32]$Height)
    $writer.Write([int16]1)
    $writer.Write([int16]24)
    $writer.Write([int32]0)
    $writer.Write([int32]$pixelSize)
    $writer.Write([int32]2835)
    $writer.Write([int32]2835)
    $writer.Write([int32]0)
    $writer.Write([int32]0)
    for ($y = $Height - 1; $y -ge 0; $y--) {
        for ($x = 0; $x -lt $Width; $x++) {
            $index = ($y * $Width + $x) * 3
            $writer.Write($Rgb[$index + 2])
            $writer.Write($Rgb[$index + 1])
            $writer.Write($Rgb[$index])
        }
        for ($pad = $Width * 3; $pad -lt $stride; $pad++) {
            $writer.Write([byte]0)
        }
    }
    $writer.Close()
}

function Save-Tone([string]$Path, [double]$Frequency) {
    $sampleRate = 22050
    $count = $sampleRate * 2
    $dataSize = $count * 2
    $stream = [System.IO.File]::Create($Path)
    $writer = New-Object System.IO.BinaryWriter($stream)
    foreach ($ch in "RIFF".ToCharArray()) { $writer.Write([byte][char]$ch) }
    $writer.Write([int32](36 + $dataSize))
    foreach ($ch in "WAVEfmt ".ToCharArray()) { $writer.Write([byte][char]$ch) }
    $writer.Write([int32]16)
    $writer.Write([int16]1)
    $writer.Write([int16]1)
    $writer.Write([int32]$sampleRate)
    $writer.Write([int32]($sampleRate * 2))
    $writer.Write([int16]2)
    $writer.Write([int16]16)
    foreach ($ch in "data".ToCharArray()) { $writer.Write([byte][char]$ch) }
    $writer.Write([int32]$dataSize)
    for ($n = 0; $n -lt $count; $n++) {
        $t = $n / [double]$sampleRate
        $sample = [Math]::Sin(2 * [Math]::PI * $Frequency * $t) * 0.16
        $writer.Write([int16]([Math]::Round($sample * 32767)))
    }
    $writer.Close()
}

$player = New-Canvas 32 32
Fill-Ellipse $player 32 32 16 12 7 7 214 164 112
Fill-Ellipse $player 32 32 16 8 8 4 92 58 32
Fill-Rect $player 32 8 18 16 10 48 96 196
Fill-Rect $player 32 10 26 5 5 48 48 64
Fill-Rect $player 32 17 26 5 5 48 48 64
Save-Bmp (Join-Path $spriteDir "player.bmp") 32 32 $player

$tree = New-Canvas 48 64
Fill-Rect $tree 48 20 40 8 20 112 72 40
Fill-Ellipse $tree 48 64 24 24 16 16 46 140 52
Fill-Ellipse $tree 48 64 16 28 8 7 70 168 74
Fill-Ellipse $tree 48 64 32 30 7 6 30 110 42
Save-Bmp (Join-Path $spriteDir "tree.bmp") 48 64 $tree

$rock = New-Canvas 40 32
Fill-Ellipse $rock 40 32 20 18 16 11 132 136 142
Fill-Ellipse $rock 40 32 14 14 6 4 168 172 178
Fill-Ellipse $rock 40 32 26 20 5 3 96 100 108
Save-Bmp (Join-Path $spriteDir "rock.bmp") 40 32 $rock

$bush = New-Canvas 36 28
Fill-Ellipse $bush 36 28 18 16 14 9 34 120 48
Fill-Ellipse $bush 36 28 10 14 6 5 58 156 70
Fill-Ellipse $bush 36 28 26 15 6 5 24 96 40
Save-Bmp (Join-Path $spriteDir "bush.bmp") 36 28 $bush

$stump = New-Canvas 40 20
Fill-Ellipse $stump 40 20 20 11 16 7 128 84 46
Fill-Ellipse $stump 40 20 20 9 10 5 168 124 72
Save-Bmp (Join-Path $spriteDir "stump.bmp") 40 20 $stump

$flower = New-Canvas 16 16
Fill-Rect $flower 16 7 8 2 7 46 130 52
Fill-Ellipse $flower 16 16 8 6 3 3 220 64 72
Fill-Ellipse $flower 16 16 8 6 1 1 240 210 70
Save-Bmp (Join-Path $spriteDir "flower.bmp") 16 16 $flower

Save-Tone (Join-Path $audioDir "forest.wav") 440
Save-Tone (Join-Path $audioDir "rocks.wav") 220
Write-Output "assets written"
