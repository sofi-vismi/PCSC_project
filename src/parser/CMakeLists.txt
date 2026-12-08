add_library(parser STATIC tinyexpr.c)
target_include_directories(parser PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_definitions(parser PRIVATE TE_POW_FROM_RIGHT TE_NAT_LOG)
target_compile_features(parser PUBLIC cxx_std_20)

target_link_libraries(parser PUBLIC domains errors)
