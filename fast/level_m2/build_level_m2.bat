@echo off
rem ============================================================
rem level_m2 BAREBONES build wrapper (PLAN_level_m2_impl.md v3.2)
rem
rem Compiles the level_m2 revision (project dir fast\level_m2, top
rem entity apf_top_apple2, device 5CEBA4F23C8) and converts the bit-
rem stream to .rbf_r. Motherboard + 128K RAM + Disk II/WOZ only:
rem no OSK video, no HDD/HDV, no Mockingboard, no a2o.
rem
rem ISOLATION: all Quartus state (db, incremental_db, output_files_level-
rem m2) lives under fast\level_m2 - the shipping src\fpga\db is never
rem read or written. ONE Quartus flow at a time still applies host-wide.
rem
rem Requires: Quartus 17.0.2 Lite (PATH or the known install dir), MSYS2
rem UCRT64 python for rbf2rbf_r + the RAM-inference gate.
rem
rem Batch-parser note: no literal parentheses inside echo text in
rem parenthesized blocks (see workspace AGENTS.md) - label flow instead.
rem ============================================================
setlocal EnableDelayedExpansion
set "PDIR=%~dp0"
if "%PDIR:~ -1%"=="\" set "PDIR=%PDIR:~0,-1%"
rem repo root = fast\level_m2\..\..
for %%I in ("%PDIR%\..\..") do set "REPO=%%~fI"
set "PY=C:\msys64\ucrt64\bin\python.exe"
set "SHIPPING_MIF=%REPO%\src\fpga\apf\build_id.mif"
set "LOCAL_MIF_DIR=%PDIR%\apf"
set "RBF=%PDIR%\output_files_levelm2\level_m2.rbf"
set "MAPRPT=%PDIR%\output_files_levelm2\level_m2.map.rpt"
set "RBFR_OUT=%REPO%\output\bitstream_level_m2.rbf_r"
set "BONE_DIR=%REPO%\sd_root\Cores\Newsdee.Apple2eBareBone"

if not exist "%PY%" goto :missingpy

cd /d "%PDIR%"

rem --- [0] preflight ---
where quartus_sh >nul 2>nul
if errorlevel 1 goto :tryquartuspath
goto :preflight2
:tryquartuspath
if exist "C:\intelfpga_lite\17.0\quartus\bin64\quartus_sh.exe" goto :addpath
echo FAILED: Quartus not found on PATH or at the 17.0.2 install dir
exit /b 1
:addpath
set "PATH=C:\intelfpga_lite\17.0\quartus\bin64;%PATH%"

:preflight2
rem pre-flow script writes apf\build_id.mif relative to CWD - dir must exist
if not exist "%LOCAL_MIF_DIR%" mkdir "%LOCAL_MIF_DIR%"

rem derivative top files present
if not exist "%PDIR%\stream_video_core_top.v" goto :errsrc
if not exist "%PDIR%\apple2e_kbd.v" goto :errsrc
if not exist "%PDIR%\level_m2.qsf" goto :errsrc

rem ROM closure staged (fatal if missing - no silent zero-fill)
for %%R in (apple2e.hex keyboard.hex ram_zero_64k.hex video2.hex) do call :chkrom "%%R"

rem record the SHIPPING build_id.mif hash - must be unchanged at the end
set "MIF_HASH_BEFORE="
if exist "%SHIPPING_MIF%" for /f "skip=1 tokens=1" %%H in ('certutil -hashfile "%SHIPPING_MIF%" SHA256 2^>nul') do if not defined MIF_HASH_BEFORE set "MIF_HASH_BEFORE=%%H"

echo === [1/4] Quartus full compile - revision level_m2 ===
quartus_sh --flow compile level_m2
if errorlevel 1 goto :err

if not exist "%RBF%" goto :errrbf

rem --- W1 RAM-inference gate (same check as the shipping build): the
rem     retained apple2e_ram_bank must map to 2 x 64KiB M10Ks ---
"%PY%" "%REPO%\tools\python\ram_bank_map_check.py" "%MAPRPT%"
if errorlevel 1 goto :errram

rem --- shipping MIF untouched? (pre-flow must write only fast\level_m2\apf) ---
if defined MIF_HASH_BEFORE (
    for /f "skip=1 tokens=1" %%H in ('certutil -hashfile "%SHIPPING_MIF%" SHA256 2^>nul') do set "MIF_HASH_AFTER=%%H"
    if not "!MIF_HASH_BEFORE!"=="!MIF_HASH_AFTER!" goto :errmif
)

echo === [2/4] Convert raw .rbf to APF .rbf_r ===
if not exist "%REPO%\output" mkdir "%REPO%\output"
"%PY%" "%REPO%\tools\python\rbf2rbf_r.py" "%RBF%" "%RBFR_OUT%"
if errorlevel 1 goto :err

echo === [3/4] Manifest set check ===
if not exist "%BONE_DIR%" goto :nostage
for %%M in (core.json data.json interact.json video.json input.json variants.json audio.json) do call :chkmanifest "%%M"
goto :stage
:stage
echo === [4/4] Stage bitstream into BareBone core dir ===
copy /y "%RBFR_OUT%" "%BONE_DIR%\bitstream.rbf_r" >nul
if errorlevel 1 goto :err
goto :done

:nostage
echo NOTE: sd_root\Cores\Newsdee.Apple2eBareBone manifests not complete -
echo       bitstream kept at %RBFR_OUT% only. Create the manifests, then
echo       re-run repackage-style staging. NEVER edit the shipping core dir.

:done
echo.
echo DONE. level_m2 built in an isolated project dir.
echo   rbf_r:  %RBFR_OUT%
echo   reports: %PDIR%\output_files_levelm2
echo   Copy sd_root\Cores\Newsdee.Apple2eBareBone to the SD card root to test.
endlocal
pause
exit /b 0

:chkrom
rem goto (not exit /b) so a failure cannot be masked by the next loop call
if exist "%PDIR%\rtl\roms\%~1" exit /b 0
goto :errrom

:chkmanifest
rem goto (not exit /b) so a failure cannot be masked by the next loop call
if exist "%BONE_DIR%\%~1" exit /b 0
goto :nostage

:missingpy
echo FAILED: MSYS2 UCRT64 python not found at %PY%
endlocal
pause
exit /b 1

:errsrc
echo FAILED: a derivative source is missing in %PDIR%
endlocal
pause
exit /b 1

:errrom
echo FAILED: ROM staging incomplete - fix before compiling
endlocal
pause
exit /b 1

:errrbf
echo FAILED: no .rbf after compile - the assembler did not run
endlocal
pause
exit /b 1

:errram
echo FAILED: RAM-inference gate - check the map report
endlocal
pause
exit /b 1

:errmif
echo FAILED: the SHIPPING build_id.mif changed during this build - abort,
echo         the pre-flow anchoring is wrong. Investigate before using.
endlocal
pause
exit /b 1

:err
echo FAILED - see output above.
endlocal
pause
exit /b 1
