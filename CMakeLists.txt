cmake_minimum_required(VERSION 3.30)
project(Compiler)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(C_TO_ASM)

add_executable(Compiler
    C_TO_ASM/BodiesHandler.cpp
    C_TO_ASM/BodiesHandler.h
    C_TO_ASM/ErrorFinderParser.cpp
    C_TO_ASM/ErrorFinderParser.h
    C_TO_ASM/Globals.hpp
    C_TO_ASM/Helper.hpp
    C_TO_ASM/Lexer.cpp
    C_TO_ASM/Lexer.h
    C_TO_ASM/main.cpp
    C_TO_ASM/Parser.cpp
    C_TO_ASM/Parser.h
    C_TO_ASM/Preprocessor.cpp
    C_TO_ASM/Preprocessor.h
    C_TO_ASM/Synthesizer.cpp
    C_TO_ASM/Synthesizer.h
    C_TO_ASM/Tokenizer.cpp
    C_TO_ASM/Tokenizer.h
    C_TO_ASM/Tokens.hpp)
