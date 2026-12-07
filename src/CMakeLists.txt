add_subdirectory(domains)
add_subdirectory(functions)
add_subdirectory(quad)
add_subdirectory(solving)
add_subdirectory(parser)

add_library(integration INTERFACE)
target_link_libraries(integration INTERFACE domains functions quad solving parser)