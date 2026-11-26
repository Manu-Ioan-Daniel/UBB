cmake_minimum_required(VERSION 3.20)
project(Lab_6)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_EXE_LINKER_FLAGS "-static")

include_directories(.)

find_package(FLEX QUIET)

if(FLEX_FOUND)
    FLEX_TARGET(AnalizorLexical analizor.l ${CMAKE_CURRENT_SOURCE_DIR}/lex.yy.cpp)
    set(FLEX_SRC ${FLEX_AnalizorLexical_OUTPUTS})
else()
    set(FLEX_SRC lex.yy.cpp)
endif()

add_executable(Lab_6
    TabelaSimboluri.h
    ${FLEX_SRC}
)
