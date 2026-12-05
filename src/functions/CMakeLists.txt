add_library(functions INTERFACE)
target_include_directories(functions INTERFACE ${PROJECT_SOURCE_DIR}/src)
target_compile_features(functions INTERFACE cxx_std_20)