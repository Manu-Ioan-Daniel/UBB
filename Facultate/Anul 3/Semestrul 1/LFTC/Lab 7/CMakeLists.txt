cmake_minimum_required(VERSION 3.20)
project(Lab_7 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(BISON 3.0 REQUIRED)
find_package(FLEX REQUIRED)

BISON_TARGET(AnalizorSintactic analizor.y ${CMAKE_CURRENT_BINARY_DIR}/parser.cpp
    DEFINES_FILE ${CMAKE_CURRENT_BINARY_DIR}/parser.h
    COMPILE_FLAGS "-Werror=conflicts-sr -Werror=conflicts-rr")
FLEX_TARGET(AnalizorLexical analizor.l ${CMAKE_CURRENT_BINARY_DIR}/lexer.cpp)
ADD_FLEX_BISON_DEPENDENCY(AnalizorLexical AnalizorSintactic)

add_executable(Lab_7 main.cpp
    ${BISON_AnalizorSintactic_OUTPUTS}
    ${FLEX_AnalizorLexical_OUTPUTS})
target_include_directories(Lab_7 PRIVATE ${CMAKE_CURRENT_BINARY_DIR})
