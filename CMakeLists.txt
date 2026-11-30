cmake_minimum_required(VERSION 3.20)
project(bmp_watermark LANGUAGES CXX)

set(CMAKE_CXX_EXTENSIONS OFF)

add_library(watermark STATIC bmp.cpp watermark.cpp)
target_compile_features(watermark PUBLIC cxx_std_17)
target_include_directories(watermark PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")

add_executable(watermark_app main.cpp)
target_link_libraries(watermark_app PRIVATE watermark)

include(CTest)
if(BUILD_TESTING)
    add_executable(test_watermark test/test_watermark.cpp)
    target_link_libraries(test_watermark PRIVATE watermark)
    add_test(NAME watermark_pixels COMMAND test_watermark)

    set(example_dir "${CMAKE_CURRENT_SOURCE_DIR}/test")
    set(result "${CMAKE_CURRENT_BINARY_DIR}/result.bmp")

    add_test(NAME watermark_example COMMAND watermark_app
        "${example_dir}/original.bmp" "${example_dir}/mark.bmp" "${result}")
    set_tests_properties(watermark_example PROPERTIES FIXTURES_SETUP example_result)

    add_test(NAME watermark_compare COMMAND "${CMAKE_COMMAND}" -E compare_files
        "${example_dir}/result.bmp" "${result}")
    set_tests_properties(watermark_compare PROPERTIES FIXTURES_REQUIRED example_result)
endif()
