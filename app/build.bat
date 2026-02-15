@echo off
set EXE=app.exe

echo Cleaning old build...
if exist %EXE% del %EXE%

echo Compiling...
gcc main.c sqlite3.c -o %EXE%

if %errorlevel% neq 0 (
    echo.
    echo Build failed
    pause
    exit /b %errorlevel%
)

echo.
echo Build successful
echo Running...
%EXE%

pause
