@echo off
if "%WATCOM%"=="" goto failed
set INCLUDE=%WATCOM%\H
wcc386 -bt=dos -w4 -fo=DRUM19.OBJ DRUM19.C
if errorlevel 1 goto failed
wlink system dos4g option quiet name PREVIEW.EXE file DRUM19.OBJ
if errorlevel 1 goto failed
copy /B /Y PREVIEW.EXE DRUM19.EXE
if errorlevel 1 goto failed
echo Ready. Run DRUM19 with DOS4GW.EXE on PATH.
goto end
:failed
echo Build failed. Check the Watcom DOS environment.
:end
