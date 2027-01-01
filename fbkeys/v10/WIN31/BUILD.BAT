@echo off
rem Run from WIN31 with the 16-bit Microsoft tools on PATH. Compile as C
rem using the small memory model.
cl /nologo /c /AS /TcFBWIN.C /G2 /GA /W3 /O1 /Zp1
if errorlevel 1 goto fail
rem Compile the dialog separately. Linking creates the program and the
rem final RC command attaches the controls to it.
rc -r FBWIN.RC
if errorlevel 1 goto fail
rem The libraries provide Windows calls, the C runtime and MIDI
rem services. The DEF file supplies Win16 memory settings.
link /NOD /NOE FBWIN.OBJ,FBWIN.EXE,,LIBW SLIBCEW MMSYSTEM,FBWIN.DEF;
if errorlevel 1 goto fail
rc FBWIN.RES FBWIN.EXE
if errorlevel 1 goto fail
echo Built FBWIN.EXE
goto end
:fail
echo Build failed. Check the 16-bit Visual C++ environment and SDK paths.
:end
