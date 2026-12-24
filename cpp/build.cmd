@echo off
setlocal
pushd "%~dp0"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"
if errorlevel 1 goto failure
if not exist build mkdir build
cl /nologo /std:c++20 /EHsc /utf-8 /W4 /Fo"build\\" /Fe"build\museum.exe" main.cpp Museum.cpp Hall.cpp Exhibit.cpp
if errorlevel 1 goto failure
popd
exit /b 0
:failure
popd
exit /b 1
