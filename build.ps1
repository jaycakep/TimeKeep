# TimeKeep Build Script
# This script automates the build process for TimeKeep application

Write-Host "====================================" -ForegroundColor Cyan
Write-Host "  TimeKeep Build Script" -ForegroundColor Cyan
Write-Host "====================================" -ForegroundColor Cyan
Write-Host ""

# Step 1: Remove old build directory
Write-Host "[1/4] Cleaning old build directory..." -ForegroundColor Yellow
if (Test-Path "build") {
    Remove-Item -Recurse -Force "build"
    Write-Host "  ✓ Old build directory removed" -ForegroundColor Green
} else {
    Write-Host "  ✓ No old build directory found" -ForegroundColor Green
}

# Step 2: Create new build directory
Write-Host "[2/4] Creating build directory..." -ForegroundColor Yellow
New-Item -ItemType Directory -Path "build" | Out-Null
Write-Host "  ✓ Build directory created" -ForegroundColor Green

# Step 3: Run CMake configuration
Write-Host "[3/4] Running CMake configuration..." -ForegroundColor Yellow
Push-Location "build"
cmake -G "Visual Studio 17 2022" ..
if ($LASTEXITCODE -ne 0) {
    Write-Host "  ✗ CMake configuration failed!" -ForegroundColor Red
    Pop-Location
    exit 1
}
Write-Host "  ✓ CMake configuration completed" -ForegroundColor Green

# Step 4: Build Release version
Write-Host "[4/4] Building Release version..." -ForegroundColor Yellow
cmake --build . --config Release
if ($LASTEXITCODE -ne 0) {
    Write-Host "  ✗ Build failed!" -ForegroundColor Red
    Pop-Location
    exit 1
}
Write-Host "  ✓ Build completed successfully" -ForegroundColor Green

Pop-Location

Write-Host ""
Write-Host "====================================" -ForegroundColor Cyan
Write-Host "  Build Complete!" -ForegroundColor Green
Write-Host "  Executable: build\Release\TimeKeep.exe" -ForegroundColor Cyan
Write-Host "====================================" -ForegroundColor Cyan
Write-Host ""
Write-Host "Run the application with: .\build\Release\TimeKeep.exe" -ForegroundColor Yellow
