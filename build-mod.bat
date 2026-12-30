@echo off
setlocal

set "CMAKE_EXE=D:\Games\HellForge\tools\cmake\bin\cmake.exe"
if not exist "%CMAKE_EXE%" (
    echo ERROR: HellForge CMake was not found at:
    echo   %CMAKE_EXE%
    goto failed
)

cd /d "%~dp0"
if errorlevel 1 goto failed

echo Configuring Dreadcone...
"%CMAKE_EXE%" --preset default
if errorlevel 1 goto failed

echo Building and staging Dreadcone...
"%CMAKE_EXE%" --build --preset default
if errorlevel 1 goto failed

echo.
echo Build succeeded. The mod was copied into HellForge's mods folder.
pause
endlocal & exit /b 0

:failed
set "RESULT=%ERRORLEVEL%"
if "%RESULT%"=="0" set "RESULT=1"
echo.
echo Build or staging failed with exit code %RESULT%.
pause
endlocal & exit /b %RESULT%
