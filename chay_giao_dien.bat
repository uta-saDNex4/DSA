@echo off
setlocal
cd /d "%~dp0"
set "PATH=C:\msys64\ucrt64\bin;C:\msys64\mingw64\bin;%PATH%"

if exist "build\DSA_QtApp.exe" (
    echo [*] Dang khoi chay build\DSA_QtApp.exe...
    start "" "%~dp0build\DSA_QtApp.exe"
    exit /b 0
)

if exist "DSA.exe" (
    echo [*] Dang khoi chay DSA.exe...
    start "" "%~dp0DSA.exe"
    exit /b 0
)

echo [!] Chua tim thay file thuc thi. Dang bien dich...
cmake -B build -G "Ninja" -DCMAKE_CXX_COMPILER="C:/msys64/ucrt64/bin/g++.exe"
cmake --build build

echo [*] Dang khoi chay build\DSA_QtApp.exe...
start "" "%~dp0build\DSA_QtApp.exe"
