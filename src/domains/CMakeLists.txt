add_library(domains INTERFACE)
target_include_directories(domains INTERFACE ${PROJECT_SOURCE_DIR}/src)
target_compile_features(domains INTERFACE cxx_std_20)