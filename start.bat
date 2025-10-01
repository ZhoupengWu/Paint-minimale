@echo off
setlocal enabledelayedexpansion

echo =========================================
echo          Compilation script SFML
echo =========================================
echo.

REM ====================================
REM CONFIGURATION
REM ====================================

set SFML_PATH=C:\SFML-2.5.1
set SRC_DIR=src
set BUILD_DIR=build
set EXECUTABLE=main.exe
set CPP_STANDARD=c++20

REM Compiler flags
set CXXFLAGS=-g -DDEBUG -Wall -Wextra -O2 -MMD -MP -std=%CPP_STANDARD%

REM SFML libraries
set SFML_LIBS=-lsfml-graphics -lsfml-window -lsfml-system

REM List of required DLLs
set SFML_DLLS=sfml-graphics-2.dll sfml-window-2.dll sfml-system-2.dll
set SFML_DLLS_DEBUG=sfml-graphics-d-2.dll sfml-window-d-2.dll sfml-system-d-2.dll

REM ====================================
REM CHECK COMPILER
REM ====================================

echo [1/5] Check g++ compiler...
where g++ >nul 2>&1

if %errorlevel% neq 0 (
    echo [ERROR] Not found g++! Install MinGW-w64
    pause
    exit /b 1
)

g++ --version | findstr "g++"
echo [OK] Compiler found
echo.

REM ====================================
REM CHECK SFML
REM ====================================

echo [2/5] Check SFML in %SFML_PATH%...

if not exist "%SFML_PATH%\include\SFML" (
    echo [ERROR] Not found SFML in %SFML_PATH%
    echo Modify the SFML_PATH variable in the script
    pause
    exit /b 1
)

if not exist "%SFML_PATH%\lib" (
    echo [ERROR] Not found SFML lib folder
    pause
    exit /b 1
)

echo [OK] SFML found
echo.

REM ====================================
REM CHECK SOURCE FILES
REM ====================================

echo [3/5] Check source files in %SRC_DIR%...
if not exist "%SRC_DIR%" (
    echo [ERROR] Not found %SRC_DIR%
    pause
    exit /b 1
)

set CPP_FILES=
set FILE_COUNT=0

for /r "%SRC_DIR%" %%f in (*.cpp) do (
    set CPP_FILES=!CPP_FILES! "%%f"
    set /a FILE_COUNT+=1
    echo    - %%~nxf
)

if "!CPP_FILES!"=="" (
    echo [ERROR] No .cpp files found in %SRC_DIR%
    pause
    exit /b 1
)

echo [OK] Found %FILE_COUNT% source files
echo.

REM ====================================
REM COMPILATION
REM ====================================
echo [4/5] Compiling...
echo Command: g++ %CXXFLAGS% [file cpp] -o %EXECUTABLE% %SFML_LIBS%
echo.

g++ %CXXFLAGS% ^
    !CPP_FILES! ^
    -o "%EXECUTABLE%" ^
    -I"%SFML_PATH%\include" ^
    -L"%SFML_PATH%\lib" ^
    %SFML_LIBS%

if %errorlevel% neq 0 (
    echo.
    echo [ERROR] Compilation failed!
    echo Check the errors above.
    pause
    exit /b 1
)

echo.
echo [OK] Compilation completed!
echo [OK] Executable created: %EXECUTABLE%
echo.

REM ====================================
REM HANDLING BUILD FOLDER FOR RESOURCES
REM ====================================
echo [5/5] Preparing resources in %BUILD_DIR%...

if not exist "%BUILD_DIR%" (
    mkdir "%BUILD_DIR%"
    echo [OK] Folder %BUILD_DIR% created
) else (
    echo [OK] Folder %BUILD_DIR% already exists
)

REM Copy SFML DLLs to build/
set DLL_COPIED=0
for %%d in (%SFML_DLLS%) do (
    if exist "%SFML_PATH%\bin\%%d" (
        echo Copying %%d (Release)...
        copy /Y "%SFML_PATH%\bin\%%d" "%BUILD_DIR%\" >nul 2>&1
        DLL_COPIED=1
        echo [OK] DLL %%d copied to %BUILD_DIR%
    ) else (
        set DLL_COPIED=0
    )
)

set DLL_COPIED_D=0
for %%d in (%SFML_DLLS_DEBUG%) do (
    if exist "%SFML_PATH%\bin\%%d" (
        echo Copying %%d (Debug)...
        copy /Y "%SFML_PATH%\bin\%%d" "%BUILD_DIR%\" >nul 2>&1
        DLL_COPIED_D=1
        echo [OK] DLL %%d copied to %BUILD_DIR%
    ) else (
        set DLL_COPIED_D=0
    )
)

if %DLL_COPIED%==0 (
    echo [WARNING] DLL SFML (release) not found in %SFML_PATH%\bin
    echo Remember to manually copy the necessary DLLs
    exit /b 1
)

if %DLL_COPIED_D%==0 (
    echo [WARNING] DLL SFML (debug) not found in %SFML_PATH%\bin
    echo Remember to manually copy the necessary DLLs
    exit /b 1
)

echo.
echo ========================================
echo             BUILD COMPLETED!
echo ========================================
echo.
echo Executable:   %EXECUTABLE% (in the root)
echo Resources:      %BUILD_DIR%\ (DLLs)
echo.
echo NOTE: To run, launch %EXECUTABLE% from the root
echo       or copy the DLLs from %BUILD_DIR% to the root
echo.
echo Do you want to run the program? (Y/N)
set /p RUN_PROGRAM=

if /i "%RUN_PROGRAM%"=="Y" (
    echo.
    echo Starting %EXECUTABLE%...
    REM Copy SFML DLLs to root for execution
    if exist "%BUILD_DIR%\*.dll" (
        copy /Y "%BUILD_DIR%\*.dll" . >nul 2>&1
    )
    start "" "%EXECUTABLE%"
)

echo.
echo Press any key to exit...
pause >nul