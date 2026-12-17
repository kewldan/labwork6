cmake_minimum_required(VERSION 3.24)

project(bmp_watermark LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(watermark_core STATIC src/bmp.cpp src/watermark.cpp)
target_include_directories(watermark_core PUBLIC src)

add_executable(watermark src/main.cpp)
target_link_libraries(watermark PRIVATE watermark_core)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(watermark_core PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(watermark PRIVATE -Wall -Wextra -Wpedantic)
endif()

include(CTest)
if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
