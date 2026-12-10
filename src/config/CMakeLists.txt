add_library(config INTERFACE)
target_include_directories(config INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_features(config INTERFACE cxx_std_20)
target_compile_definitions(config INTERFACE INTEGRATE_VERSION="${PROJECT_VERSION}")

target_link_libraries(config INTERFACE argparse errors)
