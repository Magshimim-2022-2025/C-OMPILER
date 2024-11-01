@echo off
gcc output.S -o output.exe
output.exe
echo The program has returned: %errorlevel%
pause
