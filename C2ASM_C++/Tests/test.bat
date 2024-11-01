@echo off
gcc -o output.exe output.S
output.exe
echo The program has returned: %errorlevel%
pause
