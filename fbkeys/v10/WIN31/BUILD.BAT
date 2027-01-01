@echo off
cl /nologo /c /AS /TcFBWIN.C /G2 /GA /W3 /O1 /Zp1
if errorlevel 1 goto fail
rc -r FBWIN.RC
if errorlevel 1 goto fail
link /NOD /NOE FBWIN.OBJ,FBWIN.EXE,,LIBW SLIBCEW MMSYSTEM,FBWIN.DEF;
if errorlevel 1 goto fail
rc FBWIN.RES FBWIN.EXE
if errorlevel 1 goto fail
echo Built FBWIN.EXE
goto end
:fail
echo Build failed. Check the 16-bit Visual C++ environment and SDK paths.
:end
