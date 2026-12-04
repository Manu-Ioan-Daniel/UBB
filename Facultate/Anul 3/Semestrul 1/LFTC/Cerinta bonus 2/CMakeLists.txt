cmake_minimum_required(VERSION 3.20)
project(Cerinta_bonus_2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

list(APPEND CMAKE_PROGRAM_PATH "C:/Users/Lenovo/AppData/Local/winflexbison")

find_package(BISON 3.0 REQUIRED)
find_package(FLEX REQUIRED)

BISON_TARGET(AnalizorSintactic analizor.y ${CMAKE_CURRENT_BINARY_DIR}/parser.cpp
    DEFINES_FILE ${CMAKE_CURRENT_BINARY_DIR}/parser.h
    COMPILE_FLAGS "-Werror=conflicts-sr -Werror=conflicts-rr")
FLEX_TARGET(AnalizorLexical analizor.l ${CMAKE_CURRENT_BINARY_DIR}/lexer.cpp)
ADD_FLEX_BISON_DEPENDENCY(AnalizorLexical AnalizorSintactic)

add_executable(Cerinta_bonus_2 main.cpp
    ${BISON_AnalizorSintactic_OUTPUTS}
    ${FLEX_AnalizorLexical_OUTPUTS})
target_include_directories(Cerinta_bonus_2 PRIVATE ${CMAKE_CURRENT_BINARY_DIR})
target_link_options(Cerinta_bonus_2 PRIVATE -static -static-libgcc -static-libstdc++)
