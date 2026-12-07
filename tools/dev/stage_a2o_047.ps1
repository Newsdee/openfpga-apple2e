# stage_a2o_047.ps1 - stage the a2o command-overlay build and deploy to K:
#
#   1. sanity: the compiled apf_apple2.rbf must be NEWER than the a2o RTL
#      (catches staging the stale pre-a2o bitstream)
#   2. reverse the .rbf -> bitstream.rbf_r into sd_root\Cores\Newsdee.Apple2e
#   3. copy the 9-file core set to K:\Cores\Newsdee.Apple2e
#   4. copy the test overlays (Dungeon.a2o, Ultima1.a2o) to
#      K:\Assets\apple2e\common\Overlays\
#   5. SHA256-verify every copied file, print the bitstream hash
#
# Prereq: you compiled in the RIGHT tree - apple2e-pocket-a2o (branch
# feature/a2o-command-overlay), NOT the apple2e-pocket-hdvsnd sibling:
#   cd /d E:\MiSTer\Apple-II_FPGAdev\apple2e-pocket-a2o\src\fpga
#   quartus_sh --flow compile apf_apple2
#
# Run (card in reader):
#   powershell -NoProfile -ExecutionPolicy Bypass -File stage_a2o_047.ps1
$ErrorActionPreference = "Stop"
$repo  = "E:\MiSTer\Apple-II_FPGAdev\apple2e-pocket-a2o"
$src   = "$repo\sd_root\Cores\Newsdee.Apple2e"
$dst   = "K:\Cores\Newsdee.Apple2e"
$py    = "C:\msys64\ucrt64\bin\python.exe"
$rbf   = "$repo\src\fpga\output_files_apple2e\apf_apple2.rbf"
$rbfr  = "$src\bitstream.rbf_r"
$a2oRtl = "$repo\src\fpga\core\apple2e\a2o_text_cache.v"

if (-not (Test-Path $py))  { Write-Error "MSYS2 python not found at $py"; exit 1 }
if (-not (Test-Path $dst)) { Write-Error "K:\Cores\Newsdee.Apple2e not found - is the Pocket SD in the reader?"; exit 1 }
if (-not (Test-Path $rbf)) { Write-Error "$rbf not found - did the compile finish?"; exit 1 }
if ((Get-Item $rbf).LastWriteTime -lt (Get-Item $a2oRtl).LastWriteTime) {
    Write-Error "apf_apple2.rbf ($((Get-Item $rbf).LastWriteTime)) is OLDER than the a2o RTL ($((Get-Item $a2oRtl).LastWriteTime)) - stale bitstream, recompile in $repo (branch feature/a2o-command-overlay) and re-run."
    exit 1
}

# --- 1. reverse + stage the bitstream -------------------------------------
& $py "$repo\tools\python\rbf2rbf_r.py" $rbf $rbfr
if ($LASTEXITCODE -ne 0) { Write-Error "rbf2rbf_r conversion failed"; exit 1 }

# --- 2. core set -> K: -----------------------------------------------------
$files = @("bitstream.rbf_r","core.json","interact.json","audio.json","data.json",
           "icon.bin","input.json","variants.json","video.json")
foreach ($f in $files) {
    Copy-Item (Join-Path $src $f) (Join-Path $dst $f) -Force
}

# --- 3. test overlays -> K:\Assets\apple2e\common\Overlays -----------------
$cmdDst = "K:\Assets\apple2e\common\Overlays"
New-Item -ItemType Directory -Force -Path $cmdDst | Out-Null
$overlays = @("Dungeon.a2o","Ultima1.a2o")
$ovSrc = "$repo\sd_root\Assets\apple2e\common\Overlays"
foreach ($f in $overlays) {
    Copy-Item (Join-Path $ovSrc $f) (Join-Path $cmdDst $f) -Force
}

# --- 4. verify -------------------------------------------------------------
$bad = 0
foreach ($f in $files) {
    $a = (Get-FileHash (Join-Path $src $f) -Algorithm SHA256).Hash
    $b = (Get-FileHash (Join-Path $dst $f) -Algorithm SHA256).Hash
    if ($a -ne $b) { Write-Host "MISMATCH $f"; $bad++ }
}
foreach ($f in $overlays) {
    $a = (Get-FileHash (Join-Path $ovSrc $f) -Algorithm SHA256).Hash
    $b = (Get-FileHash (Join-Path $cmdDst $f) -Algorithm SHA256).Hash
    if ($a -ne $b) { Write-Host "MISMATCH Overlays\$f"; $bad++ }
}
if ($bad -gt 0) { Write-Error "$bad file(s) mismatched after copy"; exit 1 }

$ver = (Get-Content (Join-Path $dst "core.json") -Raw) -replace "`r?`n"," "
if ($ver -match '"version"\s*:\s*"([^"]*)"') { Write-Host ("core.json version: " + $Matches[1]) }
Write-Host ("bitstream.rbf_r sha256: " + (Get-FileHash $rbfr -Algorithm SHA256).Hash)
Write-Host ("Dungeon.a2o  sha256:    " + (Get-FileHash (Join-Path $cmdDst "Dungeon.a2o") -Algorithm SHA256).Hash)
Write-Host ("Ultima1.a2o  sha256:    " + (Get-FileHash (Join-Path $cmdDst "Ultima1.a2o") -Algorithm SHA256).Hash)
Write-Host "OK: a2o build staged to K: (core set + test overlays verified)."
Write-Host "Next: card in the Pocket, power-cycle. Test: load Dungeon.a2o via the"
Write-Host "Command Overlay option, open the keyboard, CMD x2 -> Game page."
