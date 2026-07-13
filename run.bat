@echo off
setlocal enabledelayedexpansion

echo ==================================================
echo   University Management System - Build ^& Run Script
echo ==================================================

if "%1"=="clean" (
    echo Cleaning build files...
    if exist university_system.exe (
        del /f university_system.exe
        echo Cleaned university_system.exe
    )
    if exist university_system (
        del /f university_system
        echo Cleaned university_system
    )
    goto :end
)

:: Check for compiler g++
where g++ >nul 2>nul
if %errorlevel% neq 0 (
    echo [Error] g++ compiler not found in PATH.
    echo Please make sure MinGW or another GCC toolchain is installed and added to your System PATH.
    echo Press any key to exit...
    pause >nul
    exit /b 1
)

echo Compiling source files...
g++ -std=c++17 -Wall -Wextra -Iinclude src/Person.cpp src/Student.cpp src/Faculty.cpp src/Staff.cpp src/GraduateStudent.cpp src/TeachingAssistant.cpp src/Department.cpp src/Course.cpp src/University.cpp src/main.cpp -o university_system

if %errorlevel% neq 0 (
    echo [Error] Compilation failed!
    echo Press any key to exit...
    pause >nul
    exit /b %errorlevel%
)

echo [Success] Compilation succeeded!
echo Running university_system.exe...
echo --------------------------------------------------
university_system.exe
echo --------------------------------------------------
echo Program finished execution.

:end
endlocal
