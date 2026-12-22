# This module is included by the Bok root build.
set(sources
    boolean/bitset.cpp
    boolean/cover.cpp
    boolean/cube.cpp
    boolean/signed_int.cpp
    boolean/unsigned_int.cpp
)
add_library(bok_boolean STATIC ${sources})
target_include_directories(bok_boolean PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(bok_boolean PUBLIC bok_common)

if(BUILD_TESTING)
    set(test_sources
        tests/bitset_complex_tests.cpp
        tests/bitset_tests.cpp
        tests/cover_advanced_tests.cpp
        tests/cover_complex_tests.cpp
        tests/cover_tests.cpp
        tests/cube_advanced_tests.cpp
        tests/cube_complex_tests.cpp
        tests/cube_tests.cpp
        tests/integration_tests.cpp
        tests/signed_int_tests.cpp
        tests/unsigned_int_tests.cpp
    )
    if(test_sources)
        add_executable(bok_boolean_test ${test_sources})
        target_include_directories(bok_boolean_test PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/tests")
        target_link_libraries(bok_boolean_test PRIVATE bok_boolean bok_common GTest::gtest_main)
        add_test(NAME boolean COMMAND bok_boolean_test)
    endif()
endif()
