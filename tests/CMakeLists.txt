FetchContent_Declare(googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.15.2)
FetchContent_MakeAvailable(googletest)
include(GoogleTest)
add_executable(unit_tests test_point.cpp test_element.cpp 
                          test_quad.cpp test_quad_method.cpp
                          test_expression.cpp test_splitting.cpp
                          test_constraint.cpp test_expression_parser.cpp
                          test_config_reader.cpp test_output_writer.cpp
                          test_domain.cpp test_solver.cpp 
                          test_function.cpp test_mapping.cpp 
                          test_geometry.cpp test_convergence.cpp                       
                          )
target_link_libraries(unit_tests PRIVATE integration GTest::gtest_main)
gtest_discover_tests(unit_tests)