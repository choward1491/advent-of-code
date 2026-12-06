cmake_minimum_required(VERSION 3.31)
project(2026)

set(CMAKE_CXX_STANDARD 20)

add_compile_options($<$<CONFIG:Debug>:-gdwarf-4>)

add_executable(day1
               day1/solution.cpp)

add_executable(day2
               day2/solution.cpp)

add_executable(day3 day3/solution.cpp)

add_executable(day4 day4/solution.cpp)

add_executable(day5 day5/solution.cpp)

add_executable(day6 day6/solution.cpp)