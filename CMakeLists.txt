cmake_minimum_required(VERSION 3.14)
project(NumericalIntegration VERSION 1.0 LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(argparse
  GIT_REPOSITORY https://github.com/p-ranav/argparse.git
  GIT_TAG v3.1)
FetchContent_MakeAvailable(argparse)

add_subdirectory(src)
add_executable(integrate main.cpp)
target_link_libraries(integrate PRIVATE integration argparse)
target_compile_options(integrate PRIVATE -Wall -Wextra -Wpedantic)

include(CTest)
if(BUILD_TESTING)
  add_subdirectory(tests)
endif()