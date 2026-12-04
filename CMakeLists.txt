
cmake_minimum_required (VERSION 3.10)
project (NumericalIntegration 
VERSION 1.0
DESCRIPTION "Numerical Integrazion blah blah"
LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(src)

add_executable(NumericalIntegration main.cpp)

target_link_libraries(NumericalIntegartion
    PRIVATE 
        src
)
