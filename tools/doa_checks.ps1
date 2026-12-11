# The checks a Dead or Alive release must pass (tools\make_doa_release.ps1 runs them before it packs anything):
#   1. the launcher: no control registered without what a click does (check_launcher_hits.py)
#   2. the tests without a game, every *_test.exe the build made (controller ports, the two players' keys, key names)
#   3. the launcher draws every page in both languages (--snap) and exits cleanly
#   4. each game program starts its game and draws for -Seconds with no stop and no fault (the player's own unpacked games,
#      never in the repository: -Games names their folder, holding dou, doa3, doa3eu, doa3jp, doa3as, doax; one missing is skipped)
# Throws at the first failure. Without -Games, 4 is refused unless -NoGames says so.
#   tools\doa_checks.ps1 -Bin <build>\RelWithDebInfo [-Games <folder>] [-NoGames] [-Seconds 45]
param([Parameter(Mandatory = $true)][string]$Bin, [string]$Games, [switch]$NoGames, [int]$Seconds = 45)
$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
$Bin = (Resolve-Path -LiteralPath $Bin).Path
if (-not $Games -and -not $NoGames) { throw 'name the unpacked games with -Games <folder>, or say -NoGames to leave the game checks out' }
$work = Join-Path ([IO.Path]::GetTempPath()) "doa_checks_$PID"
New-Item -ItemType Directory -Force $work | Out-Null
try {
    # 1
    & python -I "$root\tools\check_launcher_hits.py" "$root\launcher_doa\src\main.cpp"
    if ($LASTEXITCODE) { throw 'the launcher has a control without an action' }

    # 2: every test the build made (CMake add_test targets: *_test.exe beside the programs)
    $tests = Get-ChildItem -LiteralPath $Bin -Filter '*_test.exe'
    if (-not $tests) { throw "no *_test.exe in $Bin`: build the test targets" }
    foreach ($t in $tests) {
        $out = & $t.FullName
        if ($LASTEXITCODE) { $out | Select-String 'FAIL'; throw "$($t.BaseName) failed" }
        "$($t.BaseName): all passed"
    }

    # 3: a copy of the launcher in a folder of its own (it writes launcher.ini beside itself)
    $l = "$work\launcher"
    New-Item -ItemType Directory -Force $l | Out-Null
    Copy-Item -LiteralPath "$Bin\Dead or Alive PC Launcher.exe" $l
    $pages = 0..8
    foreach ($lang in 'zh', 'en') {
        foreach ($p in $pages) {
            $png = "$l\$lang-$p.png"
            $proc = Start-Process -FilePath "$l\Dead or Alive PC Launcher.exe" -ArgumentList '--lang', $lang, '--snap', $png, $p -WorkingDirectory $l -PassThru -Wait
            if ($proc.ExitCode -or -not (Test-Path -LiteralPath $png) -or (Get-Item -LiteralPath $png).Length -lt 10000) {
                throw "the launcher did not draw page $p in $lang (exit $($proc.ExitCode))"
            }
        }
    }
    "launcher: $($pages.Count) pages drawn in both languages"

    # 4
    if ($Games) {
        $runs = @(
            @{ exe = 'Dead or Alive 2 Ultimate.exe'; xbe = 'dou\DOA2.xbe'; name = 'DOA2U' },
            @{ exe = 'Dead or Alive 1 Ultimate.exe'; xbe = 'dou\Doa1.xbe'; name = 'DOA1U' },
            @{ exe = 'Dead or Alive 3.exe'; xbe = 'doa3\default.xbe'; name = 'DOA3 (US)' },
            @{ exe = 'Dead or Alive 3.exe'; xbe = 'doa3eu\Default.xbe'; name = 'DOA3 (Europe)' },
            @{ exe = 'Dead or Alive 3.exe'; xbe = 'doa3jp\Default.xbe'; name = 'DOA3 (Japan)' },
            @{ exe = 'Dead or Alive 3.exe'; xbe = 'doa3as\default.xbe'; name = 'DOA3 (Asia)' },
            @{ exe = 'Dead or Alive Xtreme Beach Volleyball.exe'; xbe = 'doax\default.xbe'; name = 'DOAX' })
        foreach ($r in $runs) {
            $xbe = Join-Path $Games $r.xbe
            if (-not (Test-Path -LiteralPath $xbe)) { "$($r.name): not in $Games, skipped"; continue }
            $d = "$work\game"
            Remove-Item -Recurse -Force -LiteralPath $d -ErrorAction SilentlyContinue
            New-Item -ItemType Directory -Force "$d\hdd" | Out-Null
            $log = "$d\game.log"
            $proc = Start-Process -FilePath "$Bin\$($r.exe)" -WorkingDirectory $Bin -PassThru -Wait -ArgumentList @(
                '--background', '--offline', '--timeout', $Seconds, '--shot-every', '100000000', '--hdd', "`"$d\hdd`"", '--log', "`"$log`"", "`"$xbe`"")
            $text = if (Test-Path -LiteralPath $log) { Get-Content -LiteralPath $log -Raw } else { '' }
            $faults = [regex]::Matches($text, 'UNIMPLEMENTED (D3D|DSOUND|XPP|kernel)|VIOLATION|UNHANDLED').Count
            $frames = [regex]::Matches($text, 'frame (\d+) presented') | ForEach-Object { [int]$_.Groups[1].Value } | Measure-Object -Maximum
            $timeout = $text -match 'exit requested: timeout'
            if ($faults -or -not $timeout -or $frames.Maximum -lt 300) {
                Copy-Item -LiteralPath $log "$root\dist\check-$($r.name -replace '[^\w]', '_').log" -ErrorAction SilentlyContinue
                throw "$($r.name): $faults faults, $([int]$frames.Maximum) frames, ran to the timeout: $timeout (exit $($proc.ExitCode); its log in dist\)"
            }
            "$($r.name): ran ${Seconds} s, $([int]$frames.Maximum) frames, no faults"
        }
    } else { Write-Warning 'the games were not run (-NoGames)' }
} finally {
    Remove-Item -Recurse -Force -LiteralPath $work -ErrorAction SilentlyContinue
}
'all checks passed'
