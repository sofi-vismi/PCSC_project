add_library(quad INTERFACE)
target_include_directories(quad INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_features(quad INTERFACE cxx_std_20)
target_link_libraries(quad INTERFACE config)