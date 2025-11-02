@echo off
echo Building WaifuGram Telegram Desktop...

REM Create build directory
if not exist "build" mkdir build
cd build

REM Configure with CMake
cmake .. -DCMAKE_BUILD_TYPE=Release -DTDESKTOP_API_ID=94575 -DTDESKTOP_API_HASH=a3406de8d171bb422bb6ddf3bbd800e2

REM Build the project
cmake --build . --config Release

echo Build completed!
pause
