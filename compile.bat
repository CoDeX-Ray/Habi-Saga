@echo off
echo Compiling Habi Saga...
if not exist "build" mkdir build
g++ src\main.cpp src\core\*.cpp src\models\*.cpp src\systems\*.cpp src\ui\*.cpp -o build\HabiSaga.exe -std=c++17 -static-libgcc -static-libstdc++
if %errorlevel% neq 0 (
    echo Compilation Failed!
    exit /b %errorlevel%
)
echo Compilation Successful!
echo Application is ready to run at .\build\HabiSaga.exe
