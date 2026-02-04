cmake_minimum_required(VERSION 3.5)
project(ledas LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SOURCES
    main.cpp
    src/segemnt3d.cpp
    src/vector3d.cpp
    src/util/mathUtil.cpp
)

include_directories(${CMAKE_SOURCE_DIR})

add_executable(ledas ${SOURCES})

if (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(ledas PRIVATE -Wall -Wextra -Wpedantic)
endif()

include(CTest)
include(FetchContent)

# Prefer system-installed GoogleTest when available, otherwise fetch and build it.
find_package(GTest QUIET)
if (NOT GTest_FOUND)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.12.1.tar.gz
    )
    FetchContent_MakeAvailable(googletest)
endif()

enable_testing()

set(TEST_SOURCES
    test/test_vector3d.cpp
    test/test_mathutil.cpp
    test/test_segment3d.cpp
)

add_executable(ledas_tests ${TEST_SOURCES} src/vector3d.cpp src/util/mathUtil.cpp src/segemnt3d.cpp)
target_include_directories(ledas_tests PRIVATE ${CMAKE_SOURCE_DIR})
if (TARGET GTest::gtest_main)
    target_link_libraries(ledas_tests GTest::gtest_main)
elseif (TARGET gtest_main)
    target_link_libraries(ledas_tests gtest_main)
else()
    message(FATAL_ERROR "GoogleTest (gtest_main) target not found. Install GoogleTest or allow CMake to fetch it.")
endif()

if (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(ledas_tests PRIVATE -Wall -Wextra -Wpedantic)
endif()

include(GoogleTest)
gtest_discover_tests(ledas_tests)

# Register the test executable as a CTest test and provide a convenient target
add_test(NAME ledas_tests_run COMMAND ledas_tests)

add_custom_target(run_tests
    COMMAND ${CMAKE_CTEST_COMMAND} --output-on-failure
    DEPENDS ledas_tests
)
