add_library(domains INTERFACE)
target_include_directories(domains INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_features(domains INTERFACE cxx_std_20)

target_link_libraries(domains INTERFACE errors)