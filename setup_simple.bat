@echo off
echo Setting up CHIP-8 Emulator with bundled SDL2...

REM Create directories
if not exist lib mkdir lib
if not exist lib\include mkdir lib\include
if not exist lib\lib mkdir lib\lib
if not exist build mkdir build

echo Downloading SDL2 development libraries...
powershell -Command "Invoke-WebRequest -Uri 'https://github.com/libsdl-org/SDL/releases/download/release-2.28.5/SDL2-devel-2.28.5-mingw.tar.gz' -OutFile 'sdl2.tar.gz'"

echo Extracting SDL2...
tar -xzf sdl2.tar.gz

echo Copying SDL2 files...
xcopy /E /I SDL2-2.28.5\x86_64-w64-mingw32\include\SDL2 lib\include\SDL2
copy SDL2-2.28.5\x86_64-w64-mingw32\lib\libSDL2.a lib\lib\
copy SDL2-2.28.5\x86_64-w64-mingw32\lib\libSDL2.dll.a lib\lib\
copy SDL2-2.28.5\x86_64-w64-mingw32\bin\SDL2.dll .

echo Cleaning up...
rmdir /S /Q SDL2-2.28.5
del sdl2.tar.gz

echo Building emulator...
cd build
cmake ..
cmake --build . --config Release

echo.
echo Done! Your emulator is ready.
echo Run: build\Release\chip8-emulator.exe ^<path-to-rom^>
echo.
pause

