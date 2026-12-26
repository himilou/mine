@echo off
rem Usage: build.bat [debug^|release]   (default: debug)
setlocal
set "CONFIG=%~1"
if "%CONFIG%"=="" set "CONFIG=debug"

if /i "%CONFIG%"=="debug" (
    set "CFLAGS=/Od /MDd /D_DEBUG"
    set "LFLAGS="
) else if /i "%CONFIG%"=="release" (
    set "CFLAGS=/O2 /MD /DNDEBUG"
    set "LFLAGS=/OPT:REF /OPT:ICF /INCREMENTAL:NO"
) else (
    echo Unknown configuration "%CONFIG%". Use debug or release.
    exit /b 1
)

call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cd /d "%~dp0"
set "OUT=..\build\win\%CONFIG%"
if not exist "%OUT%" mkdir "%OUT%"
set "COMMON=/nologo /std:c++17 /EHsc /W3 /Zi /DUNICODE /D_UNICODE %CFLAGS%"

rem --- engine static library: engine.lib + engine.pdb
cl %COMMON% /c ..\engine\Board.cpp ..\engine\Timer.cpp /Fo"%OUT%\\" /Fd"%OUT%\engine.pdb" || exit /b 1
lib /nologo /OUT:"%OUT%\engine.lib" "%OUT%\Board.obj" "%OUT%\Timer.obj" || exit /b 1

rem --- resources, once winmine.rc exists
set "RES="
if exist winmine.rc (
    rc /nologo /fo "%OUT%\winmine.res" winmine.rc || exit /b 1
    set "RES=%OUT%\winmine.res"
)

rem --- application: winmine.exe + winmine.pdb
cl %COMMON% /I ..\engine winmain.cpp mainwindow.cpp boardbutton.cpp %RES% /Fo"%OUT%\\" /Fd"%OUT%\winmine_obj.pdb" /Fe"%OUT%\winmine.exe" ^
   /link /DEBUG /PDB:"%OUT%\winmine.pdb" %LFLAGS% "%OUT%\engine.lib" user32.lib gdi32.lib gdiplus.lib ole32.lib || exit /b 1
