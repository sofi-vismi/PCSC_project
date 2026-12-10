add_library(output INTERFACE)
target_include_directories(output INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_features(output INTERFACE cxx_std_20)
target_link_libraries(output INTERFACE config errors)