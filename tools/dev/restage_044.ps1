# restage_044.ps1 - copy the 0.4.4 core set from sd_root to the Pocket SD (K:)
# and verify. Run from anywhere once the card is back in the reader:
#   powershell -NoProfile -ExecutionPolicy Bypass -File restage_044.ps1
$ErrorActionPreference = "Stop"
$src = "E:\MiSTer\Apple-II_FPGAdev\apple2e-pocket\sd_root\Cores\Newsdee.Apple2e"
$dst = "K:\Cores\Newsdee.Apple2e"
if (-not (Test-Path $dst)) { Write-Error "K:\Cores\Newsdee.Apple2e not found - is the Pocket SD in the reader?"; exit 1 }
$files = @("bitstream.rbf_r","core.json","interact.json","audio.json","data.json",
          "icon.bin","input.json","variants.json","video.json")
foreach ($f in $files) {
    Copy-Item (Join-Path $src $f) (Join-Path $dst $f) -Force
}
$bad = 0
foreach ($f in $files) {
    $a = (Get-FileHash (Join-Path $src $f) -Algorithm SHA256).Hash
    $b = (Get-FileHash (Join-Path $dst $f) -Algorithm SHA256).Hash
    if ($a -ne $b) { Write-Host "MISMATCH $f"; $bad++ }
}
$ver = (Get-Content (Join-Path $dst "core.json") -Raw) -replace "`r?`n"," "
if ($ver -match '"version"\s*:\s*"([^"]*)"') { Write-Host ("core.json version: " + $Matches[1]) }
if ($bad -eq 0) {
    Write-Host "OK: 0.4.4 set staged to K: (all $files.Count files verified)."
    Write-Host "Next: put the card in the Pocket, power-cycle."
} else {
    Write-Error "$bad file(s) mismatched after copy"
}
