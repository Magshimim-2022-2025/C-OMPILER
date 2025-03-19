cmake_minimum_required(VERSION 3.30)
project(C_TO_ASM)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(C_TO_ASM
    BodiesHandler.cpp
    BodiesHandler.h
        ErrorFinderParser.cpp
        ErrorFinderParser.h
        Globals.hpp
        Lexer.cpp
        Lexer.h
        main.cpp
        Parser.cpp
        Parser.h
        Preprocessor.cpp
        Preprocessor.h
        Synthesizer.cpp
        Synthesizer.h
        Tokenizer.cpp
        Tokenizer.h
        Tokens.hpp
        Optimizer.cpp
        Optimizer.h
        SemanticAnalyzer.cpp
        SemanticAnalyzer.h
)