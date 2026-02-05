@echo off
REM TimeKeep Build Script (Batch Version)
REM This script automates the build process for TimeKeep application

echo ====================================
echo   TimeKeep Build Script
echo ====================================
echo.

REM Step 1: Remove old build directory
echo [1/4] Cleaning old build directory...
if exist build (
    rd /s /q build
    echo   [OK] Old build directory removed
) else (
    echo   [OK] No old build directory found
)

REM Step 2: Create new build directory
echo [2/4] Creating build directory...
md build
if errorlevel 1 (
    echo   [ERROR] Failed to create build directory!
    exit /b 1
)
echo   [OK] Build directory created

REM Step 3: Run CMake configuration
echo [3/4] Running CMake configuration...
cd build
cmake -G "Visual Studio 17 2022" ..
if errorlevel 1 (
    echo   [ERROR] CMake configuration failed!
    cd ..
    exit /b 1
)
echo   [OK] CMake configuration completed

REM Step 4: Build Release version
echo [4/4] Building Release version...
cmake --build . --config Release
if errorlevel 1 (
    echo   [ERROR] Build failed!
    cd ..
    exit /b 1
)
echo   [OK] Build completed successfully

cd ..

echo.
echo ====================================
echo   Build Complete!
echo   Executable: build\Release\TimeKeep.exe
echo ====================================
echo.
echo Run the application with: build\Release\TimeKeep.exe
pause
