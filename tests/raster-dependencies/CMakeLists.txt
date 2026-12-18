add_executable(test-raster-dependencies raster_dependencies.cpp)
target_include_directories(test-raster-dependencies
    PRIVATE "${PROJECT_SOURCE_DIR}/src/libes/g3d/private")
target_link_libraries(test-raster-dependencies PRIVATE grass-g3d GTest::gtest_main)
target_folder(test-raster-dependencies "Tests")
gtest_discover_tests(test-raster-dependencies)
