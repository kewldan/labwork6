include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://codeload.github.com/google/googletest/zip/refs/tags/v1.18.0
    URL_HASH SHA256=63b9c77751a5b8f492486005f67533fdc58682b67476fcb91650be5958d5195a
    DOWNLOAD_EXTRACT_TIMESTAMP ON
)
set(BUILD_GMOCK OFF)
FetchContent_MakeAvailable(googletest)

add_executable(watermark_tests watermark_test.cpp)
target_link_libraries(watermark_tests PRIVATE watermark_core GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(watermark_tests)

function(add_example_test name directory)
    set(result "${CMAKE_CURRENT_BINARY_DIR}/${name}.bmp")

    add_test(NAME ${name}_run COMMAND watermark
        "${directory}/original.bmp"
        "${directory}/watermark.bmp"
        "${result}"
    )
    set_tests_properties(${name}_run PROPERTIES FIXTURES_SETUP ${name}_result)

    add_test(NAME ${name}_compare COMMAND ${CMAKE_COMMAND} -E compare_files
        "${result}"
        "${directory}/expected.bmp"
    )
    set_tests_properties(${name}_compare PROPERTIES FIXTURES_REQUIRED ${name}_result)
endfunction()

set(examples_dir "${PROJECT_SOURCE_DIR}/examples")
add_example_test(brba "${examples_dir}/brba")
add_example_test(lion "${examples_dir}/lion")
