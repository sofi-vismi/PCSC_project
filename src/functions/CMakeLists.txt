add_library(functions INTERFACE)
target_include_directories(functions INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_features(functions INTERFACE cxx_std_20)

target_link_libraries(functions INTERFACE domains)