cmake_minimum_required(VERSION 3.16)
project(bmp_watermark LANGUAGES CXX)

add_executable(watermark src/main.cpp src/bmp.cpp src/watermark.cpp)
set_target_properties(watermark PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED YES
    CXX_EXTENSIONS NO
)
target_compile_options(watermark PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang,AppleClang>:-Wall;-Wextra;-Wpedantic>
)
