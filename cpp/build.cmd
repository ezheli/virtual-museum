@echo off
setlocal
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"
if errorlevel 1 exit /b 1
pushd "%~dp0.."
if not exist build mkdir build
pushd build
cl /nologo /std:c++20 /EHsc /utf-8 /W4 /Fe:museum.exe ..\cpp\*.cpp
set "result=%errorlevel%"
popd
popd
exit /b %result%

