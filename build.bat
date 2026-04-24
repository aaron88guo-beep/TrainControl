@echo off
"C:\Program Files\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe" "C:\Users\aaron\source\repos\TrainControl\TrainControlApp\TrainControlApp.vcxproj" /p:Configuration=Debug /p:Platform=x64 /nologo /v:normal > "C:\Users\aaron\source\repos\TrainControl\build_out.txt" 2>&1
echo Exit code: %ERRORLEVEL%
