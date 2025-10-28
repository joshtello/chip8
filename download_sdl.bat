@echo off
echo Downloading SDL2 for Windows...

REM Create lib directory
if not exist lib mkdir lib
if not exist lib\include mkdir lib\include
if not exist lib\lib mkdir lib\lib

REM Download SDL2 development libraries (64-bit)
echo Downloading SDL2...
curl -L -o SDL2-devel-2.28.5-mingw.tar.gz "https://github.com/libsdl-org/SDL/releases/download/release-2.28.5/SDL2-devel-2.28.5-mingw.tar.gz"

REM Extract
echo Extracting...
tar -xzf SDL2-devel-2.28.5-mingw.tar.gz

REM Copy files
xcopy /E /I SDL2-2.28.5\x86_64-w64-mingw32\include\SDL2 lib\include\SDL2
copy SDL2-2.28.5\x86_64-w64-mingw32\lib\libSDL2.a lib\lib\
copy SDL2-2.28.5\x86_64-w64-mingw32\lib\libSDL2.dll.a lib\lib\
copy SDL2-2.28.5\x86_64-w64-mingw32\bin\SDL2.dll .

REM Cleanup
rmdir /S /Q SDL2-2.28.5
del SDL2-devel-2.28.5-mingw.tar.gz

echo Done! SDL2 is now in the lib folder.

