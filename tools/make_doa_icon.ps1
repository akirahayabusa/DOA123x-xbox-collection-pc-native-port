# Draws launcher_doa/art/icon.ico, the icon of Dead or Alive.exe and its launcher: "DOA" in bone on a dark plate with the
# launcher's blood red bar and gold edge. Drawn here, no game art.
#   powershell -ExecutionPolicy Bypass -File tools/make_doa_icon.ps1 [-Out launcher_doa/art/icon.ico] [-Preview x.png]
param([string]$Out = "launcher_doa/art/icon.ico", [string]$Preview = "")
Add-Type -AssemblyName System.Drawing

function New-Picture([int]$n) {
    $b = New-Object System.Drawing.Bitmap($n, $n, [System.Drawing.Imaging.PixelFormat]::Format32bppArgb)
    $g = [System.Drawing.Graphics]::FromImage($b)
    $g.SmoothingMode = 'AntiAlias'
    $g.TextRenderingHint = 'AntiAliasGridFit'
    $g.Clear([System.Drawing.Color]::Transparent)
    $s = $n / 256.0
    # the plate: a rounded square
    $r = 44 * $s
    $p = New-Object System.Drawing.Drawing2D.GraphicsPath
    $a = 6 * $s; $z = 250 * $s
    $p.AddArc($a, $a, 2 * $r, 2 * $r, 180, 90)
    $p.AddArc($z - 2 * $r, $a, 2 * $r, 2 * $r, 270, 90)
    $p.AddArc($z - 2 * $r, $z - 2 * $r, 2 * $r, 2 * $r, 0, 90)
    $p.AddArc($a, $z - 2 * $r, 2 * $r, 2 * $r, 90, 90)
    $p.CloseFigure()
    $rect = New-Object System.Drawing.RectangleF(0, 0, $n, $n)
    $fill = New-Object System.Drawing.Drawing2D.LinearGradientBrush($rect, [System.Drawing.Color]::FromArgb(255, 42, 38, 48), [System.Drawing.Color]::FromArgb(255, 11, 10, 13), 90.0)
    $g.FillPath($fill, $p)
    # the slanted bar
    $g.SetClip($p)
    $bar = [System.Drawing.PointF[]]@(
        (New-Object System.Drawing.PointF((150 * $s), 0)), (New-Object System.Drawing.PointF((232 * $s), 0)),
        (New-Object System.Drawing.PointF((106 * $s), $n)), (New-Object System.Drawing.PointF((24 * $s), $n)))
    $red = New-Object System.Drawing.Drawing2D.LinearGradientBrush($rect, [System.Drawing.Color]::FromArgb(255, 224, 72, 79), [System.Drawing.Color]::FromArgb(255, 140, 28, 38), 90.0)
    $g.FillPolygon($red, $bar)
    $g.ResetClip()
    $pen = New-Object System.Drawing.Pen([System.Drawing.Color]::FromArgb(230, 207, 166, 80), [Math]::Max(1.0, 7 * $s))
    $g.DrawPath($pen, $p)
    # the letters: one path, scaled to the plate's width
    $t = New-Object System.Drawing.Drawing2D.GraphicsPath
    $fam = New-Object System.Drawing.FontFamily("Arial Black")
    $t.AddString("DOA", $fam, [int][System.Drawing.FontStyle]::Italic, 100, (New-Object System.Drawing.PointF(0, 0)), [System.Drawing.StringFormat]::GenericTypographic)
    $tb = $t.GetBounds()
    $m = New-Object System.Drawing.Drawing2D.Matrix
    $m.Translate($n / 2, $n / 2)
    $k = 206 * $s / $tb.Width
    $m.Scale($k, $k * 1.25)
    $m.Translate(-($tb.X + $tb.Width / 2), -($tb.Y + $tb.Height / 2))
    $t.Transform($m)
    $edge = New-Object System.Drawing.Pen([System.Drawing.Color]::FromArgb(255, 11, 10, 13), [Math]::Max(1.5, 12 * $s))
    $edge.LineJoin = 'Round'
    $g.DrawPath($edge, $t)
    $g.FillPath((New-Object System.Drawing.SolidBrush([System.Drawing.Color]::FromArgb(255, 236, 231, 221))), $t)
    $g.Dispose()
    return $b
}

$sizes = 256, 64, 48, 32, 24, 16
$pngs = @()
foreach ($n in $sizes) {
    $b = New-Picture $n
    $ms = New-Object System.IO.MemoryStream
    $b.Save($ms, [System.Drawing.Imaging.ImageFormat]::Png)
    $pngs += , $ms.ToArray()
    if ($Preview -and $n -eq 256) { $b.Save([System.IO.Path]::GetFullPath((Join-Path (Get-Location) $Preview))) }
    $b.Dispose()
}
$o = New-Object System.IO.MemoryStream
$w = New-Object System.IO.BinaryWriter($o)
$w.Write([uint16]0); $w.Write([uint16]1); $w.Write([uint16]$sizes.Count)
$at = 6 + 16 * $sizes.Count
for ($i = 0; $i -lt $sizes.Count; $i++) {
    $d = $sizes[$i] % 256
    $w.Write([byte]$d); $w.Write([byte]$d); $w.Write([byte]0); $w.Write([byte]0)
    $w.Write([uint16]1); $w.Write([uint16]32); $w.Write([uint32]$pngs[$i].Length); $w.Write([uint32]$at)
    $at += $pngs[$i].Length
}
foreach ($p in $pngs) { $w.Write($p) }
[System.IO.File]::WriteAllBytes([System.IO.Path]::GetFullPath((Join-Path (Get-Location) $Out)), $o.ToArray())
"icon: $($o.Length) bytes"
