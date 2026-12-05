FetchContent_Declare(googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.15.2)
FetchContent_MakeAvailable(googletest)
include(GoogleTest)
add_executable(unit_tests test_quad.cpp test_element.cpp)
target_link_libraries(unit_tests PRIVATE integration GTest::gtest_main)
gtest_discover_tests(unit_tests)