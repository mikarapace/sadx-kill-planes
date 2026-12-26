@echo off
rem Usage: build.bat <path to sadx-mod-loader\SADXModLoader\include>
call "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars32.bat" >nul
set "INC=%~f1"
cd /d "%~dp0"
if not exist obj mkdir obj
cl /nologo /std:c++17 /permissive- /O2 /MT /EHsc /LD /DWIN32_LEAN_AND_MEAN /DNOMINMAX /I "%INC%" mod.cpp /Foobj\ /Fe:mod\sadx-kill-planes.dll /link /IMPLIB:obj\mod.lib user32.lib
