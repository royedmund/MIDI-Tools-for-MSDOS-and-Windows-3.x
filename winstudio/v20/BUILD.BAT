@echo off
rem Run in the WIN20 directory from the Watcom DOS environment.
if "%WATCOM%"=="" goto failed
set INCLUDE=%WATCOM%\H\WIN;%WATCOM%\H
wcc -bt=windows -ml -zW -w4 -fo=WINSTUD.OBJ WINSTUD.C
if errorlevel 1 goto failed
wcc -bt=windows -ml -zW -w4 -fo=PORTS.OBJ PORTS.C
if errorlevel 1 goto failed
wcc -bt=windows -ml -zW -w4 -fo=SONG.OBJ SONG.C
if errorlevel 1 goto failed
if exist PREVIEW.EXE del PREVIEW.EXE
wlink @WINSTUD.LNK
if errorlevel 1 goto failed
if not exist PREVIEW.EXE goto failed
copy /b /y PREVIEW.EXE WINSTUD.EXE
if errorlevel 1 goto failed
del PREVIEW.EXE
echo Success. Start WINSTUD.EXE inside Windows.
goto end
:failed
echo Build failed. Check the Win16 headers and libraries.
:end
