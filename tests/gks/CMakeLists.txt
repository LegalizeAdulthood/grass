find_package(PNG REQUIRED)

add_executable(test-gks-png package_png.cpp)
target_link_libraries(test-gks-png PRIVATE GKS::gks GKS::gks-error PNG::PNG)
target_folder(test-gks-png "Tests")

add_test(NAME GKS.PackagePng
    COMMAND test-gks-png "${CMAKE_CURRENT_BINARY_DIR}/package-$<CONFIG>.png")

if("win32" IN_LIST VCPKG_MANIFEST_FEATURES)
    add_executable(test-gks-win32 workstation.cpp)
    target_link_libraries(test-gks-win32 PRIVATE GKS::gks GKS::gks-error)
    target_folder(test-gks-win32 "Tests")
    add_test(NAME GKS.Win32Workstation COMMAND test-gks-win32)
endif()
