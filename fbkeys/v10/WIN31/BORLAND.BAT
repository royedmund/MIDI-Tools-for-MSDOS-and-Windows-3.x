@echo off
rem Borland C++ 3.1 DOS command line for a 16-bit Windows application
rem Edit these two defaults or set BCROOT and WINROOT before running.
if "%BCROOT%"=="" set BCROOT=C:\BORLANDC
if "%WINROOT%"=="" set WINROOT=C:\WINDOWS
if not exist %BCROOT%\LIB\C0WS.OBJ goto nopath
if not exist %BCROOT%\INCLUDE\MMSYSTEM.H goto nohdr
rem Prefer the installed multimedia import library. If needed, IMPLIB
rem builds a local import library from the Windows DLL.
set FBMM=
if exist %BCROOT%\LIB\MMSYSTEM.LIB goto mmlib
if not exist %WINROOT%\SYSTEM\MMSYSTEM.DLL goto compile
if not exist %BCROOT%\BIN\IMPLIB.EXE goto compile
%BCROOT%\BIN\IMPLIB.EXE FBMM.LIB %WINROOT%\SYSTEM\MMSYSTEM.DLL
if errorlevel 1 goto fail
set FBMM=FBMM.LIB
goto compile
:mmlib
set FBMM=MMSYSTEM.LIB
:compile
rem Compile as C for small-model Windows. Keep the matching startup
rem object and libraries in the TLINK command.
%BCROOT%\BIN\BCC -c -W -ms -P- -I%BCROOT%\INCLUDE FBWIN.C
if errorlevel 1 goto fail
%BCROOT%\BIN\BRC -r -i%BCROOT%\INCLUDE FBWIN.RC
if errorlevel 1 goto fail
%BCROOT%\BIN\TLINK /Tw /c /L%BCROOT%\LIB c0ws fbwin,fbwin,fbwin,cws import %FBMM%,fbwin.def
if errorlevel 1 goto fail
rem Attach the compiled dialog after linking so resource 1 is available
rem to WinMain.
%BCROOT%\BIN\BRC FBWIN.RES FBWIN.EXE
if errorlevel 1 goto fail
echo Built FBWIN.EXE for Windows 3.1
goto end
:nopath
echo Set BCROOT to your Borland C++ 3.1 directory including the drive.
goto end
:nohdr
echo Install the Windows 3.1 headers including MMSYSTEM.H for Borland.
goto end
:fail
echo Build failed. Check compiler paths and Windows multimedia imports.
:end
set FBMM=
