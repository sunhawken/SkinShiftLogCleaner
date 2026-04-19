@echo off
setlocal

set DEST=G:\SteamLibrary\steamapps\common\SkyrimVR\Data\SKSE\Plugins

cmake -B build -G "Visual Studio 18 2026" -A x64 || exit /b 1
cmake --build build --config Release || exit /b 1

copy /Y "build\Release\SkinShiftLogCleaner.dll" "%DEST%"
echo Done. Plugin installed to %DEST%
