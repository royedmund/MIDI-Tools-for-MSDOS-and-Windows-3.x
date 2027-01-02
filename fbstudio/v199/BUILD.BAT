@echo off
rem Build for the 32-bit DOS register calling convention.
if "%WATCOM%"=="" goto noroot
if not exist %WATCOM%\H\STDIO.H goto badroot
if not exist %WATCOM%\LIB386\DOS\CLIB3R.LIB goto nolib
if not exist STUDIO.C goto nosrc
set INCLUDE=%WATCOM%\H
wcc386 -bt=dos -3r -mf -w4 -fo=STUDIO.OBJ STUDIO.C
if errorlevel 1 goto compile
rem Give the linker the DOS runtime path even with mixed Win16/DOS tools.
wlink system dos4g libpath %WATCOM%\LIB386\DOS library clib3r.lib name STUDIO.EXE file STUDIO.OBJ
if errorlevel 1 goto link
rem Keep the former preview name available for existing launchers.
copy /B /Y STUDIO.EXE PREVIEW.EXE
if errorlevel 1 goto nocopy
echo Ready. Run STUDIO.EXE with DOS4GW.EXE on PATH.
if exist STUDIO.COM echo Older STUDIO.COM found. Type STUDIO.EXE in full.
goto end
:noroot
echo WATCOM is unset. Start the Open Watcom DOS environment.
goto end
:badroot
echo Cannot find %WATCOM%\H\STDIO.H
echo Check the WATCOM installation directory.
goto end
:nolib
echo Cannot find %WATCOM%\LIB386\DOS\CLIB3R.LIB
echo Check WATCOM or install Open Watcom 32-bit DOS target libraries.
goto end
:nosrc
echo Run BUILD in the folder containing STUDIO.C and its headers.
goto end
:compile
echo Compile failed. Check WCC386 and the first error above.
goto end
:link
echo Link failed. Check WLINK and its DOS4G system definition.
echo DOS library directory is %WATCOM%\LIB386\DOS
goto end
:nocopy
echo STUDIO.EXE built. Could not refresh PREVIEW.EXE.
:end
