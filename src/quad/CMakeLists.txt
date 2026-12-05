add_library(quad INTERFACE)
target_include_directories(quad INTERFACE ${PROJECT_SOURCE_DIR}/src)
target_compile_features(quad INTERFACE cxx_std_20)