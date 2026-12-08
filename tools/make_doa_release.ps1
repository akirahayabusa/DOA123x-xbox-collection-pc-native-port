# Packs Dead or Alive's release: dist\doa-pc-<version>-win32.zip with one folder, DOA-PC\ (launcher, game programs, hayabusa.dll, the
# files made ahead of seed_doa\, the background pictures, both READMEs, LICENSE.txt), and a -symbols zip to read crash reports with.
# The version is DOA_VERSION_STRING of loader\CMakeLists.txt. As tools\make_release.ps1, Ninja Gaiden's.
# Nothing is packed before tools\doa_checks.ps1 has passed: the launcher's controls, the tests without a game, the
# launcher's pages, and each game program on the player's own unpacked games (-GameFolder; -NoGames leaves them out).
#   tools\make_doa_release.ps1 -Bin <build>\RelWithDebInfo -GameFolder <folder of dou, doa3, doa3eu, doa3jp, doa3as, doax>
param([Parameter(Mandatory = $true)][string]$Bin, [string]$GameFolder, [switch]$NoGames)
$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
$Bin = (Resolve-Path -LiteralPath $Bin).Path
if (-not $GameFolder -and -not $NoGames) { throw 'name the unpacked games with -GameFolder <folder>, or say -NoGames to leave the game checks out' }
if ((Get-Content -LiteralPath "$root\loader\CMakeLists.txt" -Raw) -notmatch 'set\(DOA_VERSION_STRING "([^"]+)"\)') { throw 'no DOA_VERSION_STRING' }
$version = $Matches[1]

$games = 'Dead or Alive 1 Ultimate.exe', 'Dead or Alive 2 Ultimate.exe', 'Dead or Alive 3.exe', 'Dead or Alive Xtreme Beach Volleyball.exe'
$programs = @('Dead or Alive PC Launcher.exe') + $games + @('hayabusa.dll')
$seeds = 'draw_states.bin', 'shader_seed.bin', 'texture_pool.txt', 'vertex_programs.bin'
$art = 'doa1.jpg', 'doa2.jpg', 'doa3.jpg', 'doax.jpg'

# The programs must be of this version: a build made before the number changed would ship under the new one
foreach ($p in @('Dead or Alive PC Launcher.exe') + $games) {
    $v = (Get-Item -LiteralPath "$Bin\$p").VersionInfo.ProductVersion
    if ($v -ne $version) { throw "$p is version $v, not ${version}: build again" }
}

# The checks (they throw at the first failure)
$check = @{ Bin = $Bin }
if ($GameFolder) { $check.Games = $GameFolder }
if ($NoGames) { $check.NoGames = $true }
& "$PSScriptRoot\doa_checks.ps1" @check

# A program Windows Defender flags is not shipped; with Defender off (another antivirus) it is only said
$mp = "$env:ProgramFiles\Windows Defender\MpCmdRun.exe"
$av = Get-MpComputerStatus -ErrorAction SilentlyContinue
if ((Test-Path $mp) -and $av -and $av.AntivirusEnabled) {
    foreach ($p in $programs) {
        $r = & $mp -Scan -ScanType 3 -File "$Bin\$p" -DisableRemediation | Out-String
        if ($r -notmatch 'found no threats') { throw "Windows Defender flags ${p}:`n$r" }
    }
    'Windows Defender: the programs are clean'
} else { Write-Warning 'Windows Defender is off or missing: the programs were not scanned' }

$dist = "$root\dist"
$stage = "$dist\_stage-$PID"
$out = "$stage\DOA-PC"
$sym = "$stage-symbols"
New-Item -ItemType Directory -Force "$out\art", $sym | Out-Null
try {
    foreach ($p in $programs) { Copy-Item -LiteralPath "$Bin\$p" $out }
    foreach ($s in $seeds) { Copy-Item -LiteralPath "$root\seed_doa\$s" $out }
    foreach ($a in $art) { Copy-Item -LiteralPath "$root\launcher_doa\art\$a" "$out\art" }
    Copy-Item -LiteralPath "$root\README.md", "$root\README.en.md" $out
    Copy-Item -LiteralPath "$root\LICENSE" "$out\LICENSE.txt"
    foreach ($p in 'hayabusa.pdb', 'hayabusa.map', 'Dead or Alive PC Launcher.pdb') { Copy-Item -LiteralPath "$Bin\$p" $sym }

    $name = "$dist\doa-pc-$version-win32"
    Compress-Archive -Path "$stage\*" -DestinationPath "$name.zip" -Force
    Compress-Archive -Path "$sym\*" -DestinationPath "$name-symbols.zip" -Force
} finally {
    Remove-Item -Recurse -Force -LiteralPath $stage, $sym
}
foreach ($z in "$name.zip", "$name-symbols.zip") {
    '{0}  {1:N0} bytes  sha256 {2}' -f (Split-Path $z -Leaf), (Get-Item -LiteralPath $z).Length, (Get-FileHash -LiteralPath $z -Algorithm SHA256).Hash.ToLower()
}
