@echo off
cd /d "%~dp0"
set W="%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if exist %W% for /f "usebackq delims=" %%i in (`%W% -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -find MSBuild\**\Bin\MSBuild.exe`) do set M=%%i
if not defined M (
    echo Install Visual Studio with "Desktop development with C++" first.
    pause
    exit /b 1
)
for %%c in (App DLL) do "%M%" "ImGUIlight.vcxproj" /nologo /v:m /m /p:Configuration=%%c /p:Platform=x64 || (
    if not "%1"=="q" pause
    exit /b 1
)
echo Built ImGUIlight.exe and ImGUIlight.dll
if not "%1"=="q" pause
