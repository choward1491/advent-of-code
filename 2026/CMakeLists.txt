cmake_minimum_required(VERSION 3.31)
project(2026)

set(CMAKE_CXX_STANDARD 20)
list(APPEND CMAKE_PREFIX_PATH "/opt/local")
add_compile_options($<$<CONFIG:Debug>:-gdwarf-4>)
find_package(Armadillo REQUIRED)

add_executable(day1
               day1/solution.cpp)

add_executable(day2
               day2/solution.cpp)

add_executable(day3 day3/solution.cpp)

add_executable(day4 day4/solution.cpp)

add_executable(day5 day5/solution.cpp)

add_executable(day6 day6/solution.cpp)

add_executable(day7 day7/solution.cpp)
target_include_directories(day7 PRIVATE ${ARMADILLO_INCLUDE_DIRS})
target_link_libraries(day7 PRIVATE ${ARMADILLO_LIBRARIES})

add_executable(day8 day8/solution.cpp)

add_executable(day9 day9/solution.cpp)