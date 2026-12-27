@echo off
setlocal
set "PATH=C:\devkitPro\msys2\usr\bin;%PATH%"
set "DEVKITPRO=/opt/devkitpro"
cd /d "%~dp0"

if exist build\3ds\Makefile goto build
cmake --preset 3ds
if errorlevel 1 exit /b 1

:build
cmake --build --preset 3ds -j4
if errorlevel 1 exit /b 1

if /i "%~1"=="run" start "" "C:\Program Files\Azahar\azahar.exe" "%~dp0build\3ds\game\GameProject.3dsx"