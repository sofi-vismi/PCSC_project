add_library(errors INTERFACE)
target_include_directories(errors INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_features(errors INTERFACE cxx_std_20)
