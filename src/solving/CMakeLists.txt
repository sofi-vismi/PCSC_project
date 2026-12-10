add_library(solving INTERFACE)
target_include_directories(solving INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_features(solving INTERFACE cxx_std_20)

target_link_libraries(solving INTERFACE domains functions quad errors config)