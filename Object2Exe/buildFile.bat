@echo off


if "%1" equ "" goto disable_verbose
if "%1" equ "-h" goto print_help
if "%1" equ "--test-linker" goto linktest

dotnet run testing/test.o testing/test1.o testing/test2.o --v
goto end

:disable_verbose
dotnet run testing/test.o testing/test1.o testing/test2.o
goto end

:linktest
dotnet run testing/test4/test.o testing/test4/printf.o testing/test4/msvcrt_defs.o testing/test4/msvcrt_head.o testing/test4/iob.o  testing/test4/test2.o testing/test4/noClueDefs.o
goto end

:print_help
echo ------HELP MENU------
echo -v enters verbose mode
echo -h prints this help menu

goto end

:end
pause