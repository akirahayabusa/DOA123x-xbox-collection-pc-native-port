# Drives a running launcher window with real mouse messages and captures the window after each step, to test that clicks
# work (the --snap options draw a state without clicking). Coordinates are the launcher's own (1180 x 700, before DPI and
# window scaling).
#   tools\launcher_click_test.ps1 -Exe <launcher.exe> -Out <folder> -Steps "click:100,506;wheel:-10;snap:a;click:850,500;snap:b"
param([Parameter(Mandatory = $true)][string]$Exe, [Parameter(Mandatory = $true)][string]$Out, [string]$Steps)
$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName System.Drawing
Add-Type @'
using System;
using System.Runtime.InteropServices;
public static class W {
    [DllImport("user32.dll")] public static extern bool PostMessage(IntPtr h, uint m, IntPtr w, IntPtr l);
    [DllImport("user32.dll")] public static extern bool GetClientRect(IntPtr h, out RECT r);
    [DllImport("user32.dll")] public static extern bool ClientToScreen(IntPtr h, ref POINT p);
    [DllImport("user32.dll")] public static extern bool PrintWindow(IntPtr h, IntPtr dc, uint flags);
    [DllImport("user32.dll")] public static extern bool SetForegroundWindow(IntPtr h);
    [DllImport("user32.dll")] public static extern bool SetProcessDPIAware();
    public struct RECT { public int L, T, R, B; }
    public struct POINT { public int X, Y; }
}
'@
[W]::SetProcessDPIAware() | Out-Null # real pixels: the launcher is DPI aware, its client size and clicks are in them
New-Item -ItemType Directory -Force $Out | Out-Null
$p = Start-Process -FilePath $Exe -WorkingDirectory (Split-Path $Exe) -PassThru
$h = [IntPtr]::Zero
for ($i = 0; $i -lt 50 -and $h -eq [IntPtr]::Zero; $i++) { Start-Sleep -Milliseconds 200; $p.Refresh(); $h = $p.MainWindowHandle }
if ($h -eq [IntPtr]::Zero) { throw 'no window' }
Start-Sleep -Milliseconds 800
$r = New-Object W+RECT
[W]::GetClientRect($h, [ref]$r) | Out-Null
$scale = ($r.R - $r.L) / 1180.0
"client {0}x{1}, scale {2:N3}" -f ($r.R - $r.L), ($r.B - $r.T), $scale
function Pos($x, $y) { $px = [int]($x * $scale); $py = [int]($y * $scale); [IntPtr](($py -shl 16) -bor ($px -band 0xFFFF)) }
foreach ($s in $Steps.Split(';')) {
    $kind, $arg = $s.Split(':', 2)
    switch ($kind) {
        'click' {
            $x, $y = $arg.Split(',')
            $l = Pos ([double]$x) ([double]$y)
            [W]::PostMessage($h, 0x200, [IntPtr]0, $l) | Out-Null   # WM_MOUSEMOVE
            [W]::PostMessage($h, 0x201, [IntPtr]1, $l) | Out-Null   # WM_LBUTTONDOWN
            [W]::PostMessage($h, 0x202, [IntPtr]0, $l) | Out-Null   # WM_LBUTTONUP
        }
        'wheel' { # notches (negative: down), at the window's middle in screen coordinates
            $pt = New-Object W+POINT; $pt.X = [int](($r.R - $r.L) / 2); $pt.Y = [int](($r.B - $r.T) / 2)
            [W]::ClientToScreen($h, [ref]$pt) | Out-Null
            $n = [int]$arg
            for ($k = 0; $k -lt [Math]::Abs($n); $k++) {
                $delta = if ($n -lt 0) { -120 } else { 120 }
                [W]::PostMessage($h, 0x20A, [IntPtr](($delta -band 0xFFFF) -shl 16), [IntPtr](($pt.Y -shl 16) -bor ($pt.X -band 0xFFFF))) | Out-Null
                Start-Sleep -Milliseconds 60
            }
        }
        'snap' {
            Start-Sleep -Milliseconds 700
            $bmp = New-Object System.Drawing.Bitmap ($r.R - $r.L), ($r.B - $r.T)
            $g = [System.Drawing.Graphics]::FromImage($bmp)
            $dc = $g.GetHdc(); [W]::PrintWindow($h, $dc, 3) | Out-Null; $g.ReleaseHdc($dc); $g.Dispose()
            $bmp.Save((Join-Path $Out "$arg.png")); $bmp.Dispose()
        }
        'wait' { Start-Sleep -Milliseconds ([int]$arg) }
    }
    Start-Sleep -Milliseconds 300
}
Stop-Process -Id $p.Id
