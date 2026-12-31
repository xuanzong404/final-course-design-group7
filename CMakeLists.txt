cmake_minimum_required(VERSION 3.20)
project(final_course_design_group7 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(campus_market
        src/main.cpp
        src/list.cpp
        src/file.cpp
        src/features.cpp
        src/alert.cpp
)

add_executable(list_test tests/list_test.cpp src/list.cpp)
add_executable(alert_test tests/alert_test.cpp src/list.cpp src/alert.cpp)