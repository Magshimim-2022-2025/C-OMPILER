@echo off


if "%1" equ "" goto disable_verbose
if "%1" equ "-h" goto print_help

dotnet run testing/test.o testing/test1.o testing/test2.o --v
goto end

:disable_verbose
dotnet run testing/test.o testing/test1.o testing/test2.o
goto end

:print_help
echo ------HELP MENU------
echo -v enters verbose mode
echo -h prints this help menu

goto end

:end
pause