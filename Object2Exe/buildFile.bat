@echo off


if not "%1" equ "v" goto disable_verbose
dotnet run testing/test.o testing/test1.o testing/test2.o --v
goto :end

:disable_verbose
dotnet run testing/test.o testing/test1.o testing/test2.o

:end
pause