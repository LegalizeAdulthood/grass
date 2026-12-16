find_package(PNG REQUIRED)

add_executable(test-gks-png package_png.cpp)
target_link_libraries(test-gks-png PRIVATE GKS::gks GKS::gks-error PNG::PNG)
target_folder(test-gks-png "Tests")

add_test(NAME GKS.PackagePng
    COMMAND test-gks-png "${CMAKE_CURRENT_BINARY_DIR}/package-$<CONFIG>.png")
