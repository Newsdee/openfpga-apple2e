@echo off
setlocal
rem ================================================================
rem tb_applemouse - build + run the donor Apple Mouse II card TB
rem Run from a REGULAR cmd window. AV-block aware (g++ probe gate).
rem See docs/PLAN_MOUSE_2026-12-05.md section 8 for the recipe.
rem ================================================================

set VERILATOR_ROOT=C:\msys64\ucrt64\share\verilator
set PATH=C:\msys64\ucrt64\bin;C:\msys64\usr\bin;C:\msys64\tmp\makeshim;%PATH%
set SHELL=C:\msys64\usr\bin\sh
set TMP=C:\msys64\tmp
set TEMP=C:\msys64\tmp
set TMPDIR=C:\msys64\tmp

rem CWD must be jt6805 for the .vh include resolution
cd /d E:\MiSTer\Apple-II_FPGAdev\apple2e-pocket\src\fpga\core\mouse\jt6805
if errorlevel 1 goto :err_cwd

rem ---- AV gate: does g++ survive a trivial compile? ----
> %TMP%\probe.c echo long probe_var;
g++ -c -o %TMP%\probe.o %TMP%\probe.c
if errorlevel 1 goto :av_blocked

rem ---- clean build dir ----
if exist C:\Temp\mouse_tb_obj rmdir /s /q C:\Temp\mouse_tb_obj

rem ---- codegen (verilator's implicit make step may fail harmlessly;
rem      the generated .mk + sources are what we need) ----
verilator_bin.exe --binary --timing -sv -Wno-fatal --Mdir C:\Temp\mouse_tb_obj E:\MiSTer\Apple-II_FPGAdev\apple2e-pocket\verilog\tb\tb_applemouse.sv ..\applemouse.v ..\pia6821.v ..\applemouse_rom.v ..\applemouse_mcu_rom.v jt6805.v jt6805_regs.v jt6805_ctrl.v jt6805_alu.v jtframe_6805mcu.v
if not exist C:\Temp\mouse_tb_obj\Vtb_applemouse.mk goto :codegen_failed

rem ---- link via the shim make (mingw32-make renamed make.exe) ----
make -C C:\Temp\mouse_tb_obj -f Vtb_applemouse.mk -j1
if errorlevel 1 goto :link_failed

rem ---- run from the jt6805 dir: the 6805 microcode ROM loads via
rem      $readmemb(6805.uc) resolved from the process CWD (this TB
rem      instantiates only the mouse card - no repo-root ROM contract) ----
C:\Temp\mouse_tb_obj\Vtb_applemouse +EXPLORE
set RC=%errorlevel%
if %RC% neq 0 goto :tb_failed
echo.
echo === TB RAN: look for TB_APPLEMUSE_PASS above ===
goto :eof

:av_blocked
echo.
echo AV BLOCK ACTIVE: the g++ probe died. No C++ link possible right now.
echo This block flaps on its own 30-60 min cycles. Re-run this bat later.
goto :eof

:codegen_failed
echo.
echo CODEGEN FAILED: no Vtb_applemouse.mk produced. See output above.
goto :eof

:link_failed
echo.
echo LINK FAILED: see the g++ output above.
goto :eof

:tb_failed
echo.
echo TB EXITED NONZERO: see the output above.
goto :eof

:err_cwd
echo Cannot cd into the jt6805 source dir. Check the path.
goto :eof
