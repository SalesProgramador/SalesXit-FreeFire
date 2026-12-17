@echo off
setlocal
cd /d %~dp0\..

if not exist build mkdir build
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
if errorlevel 1 (
  echo [!] CMake configure failed. Trying default generator...
  cmake -S . -B build
)
cmake --build build --config Release
if errorlevel 1 (
  echo [!] Build failed.
  exit /b 1
)

echo.
echo [OK] Build finished. Check build\bin\Release\SalesXit.exe
endlocal
