@echo off
setlocal

cd /d "%~dp0"

set "VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\Common7\Tools\VsDevCmd.bat"

if not exist "%VSDEVCMD%" (
    echo Visual Studio Build Tools not found.
    echo Open "Developer Command Prompt for VS 2022" and run:
    echo cl /EHsc main.cpp /Fe:efficiency.exe
    exit /b 1
)

call "%VSDEVCMD%" -arch=x64 -host_arch=x64

cl /EHsc main.cpp /Fe:efficiency.exe
if errorlevel 1 (
    echo Build failed.
    exit /b 1
)

echo.
echo Build complete: efficiency.exe
echo Run it with:
echo efficiency.exe
