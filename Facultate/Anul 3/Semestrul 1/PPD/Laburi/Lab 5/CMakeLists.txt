cmake_minimum_required(VERSION 3.16)
project(Lab5)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

add_executable(Lab5 main.cpp)
target_link_libraries(Lab5 PRIVATE Threads::Threads)
