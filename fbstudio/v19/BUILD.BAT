@echo off
rem Build for the 32-bit DOS register calling convention.
if "%WATCOM%"=="" goto noroot
if not exist %WATCOM%\H\STDIO.H goto badroot
if not exist %WATCOM%\LIB386\DOS\CLIB3R.LIB goto nolib
if not exist DRUM19.C goto nosrc
set INCLUDE=%WATCOM%\H
wcc386 -bt=dos -3r -mf -w4 -fo=DRUM19.OBJ DRUM19.C
if errorlevel 1 goto compile
rem Give the linker the DOS runtime path even with mixed Win16/DOS tools.
wlink system dos4g libpath %WATCOM%\LIB386\DOS library clib3r.lib name PREVIEW.EXE file DRUM19.OBJ
if errorlevel 1 goto link
copy /B /Y PREVIEW.EXE DRUM19.EXE
if errorlevel 1 goto nocopy
echo Ready. Run DRUM19 with DOS4GW.EXE on PATH.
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
echo Run BUILD in the folder containing DRUM19.C and its headers.
goto end
:compile
echo Compile failed. Check WCC386 and the first error above.
goto end
:link
echo Link failed. Check WLINK and its DOS4G system definition.
echo DOS library directory is %WATCOM%\LIB386\DOS
goto end
:nocopy
echo Copy failed. Check available space and write access.
:end
