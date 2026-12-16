find_package(PNG REQUIRED)

add_executable(test-gks-png package_png.cpp)
target_link_libraries(test-gks-png PRIVATE GKS::gks GKS::gks-error PNG::PNG)
target_folder(test-gks-png "Tests")

add_test(NAME GKS.PackagePng
    COMMAND test-gks-png "${CMAKE_CURRENT_BINARY_DIR}/package-$<CONFIG>.png")

function(add_gks_workstation_test feature test_name)
    if(feature IN_LIST VCPKG_MANIFEST_FEATURES)
        add_executable(test-gks-${feature} workstation.cpp)
        if(feature STREQUAL "x11")
            target_compile_definitions(test-gks-${feature} PRIVATE GRASS_TEST_GKS_X11)
        endif()
        target_link_libraries(test-gks-${feature} PRIVATE GKS::gks GKS::gks-error)
        target_folder(test-gks-${feature} "Tests")
        add_test(NAME ${test_name} COMMAND test-gks-${feature})
    endif()
endfunction()

add_gks_workstation_test(win32 GKS.Win32Workstation)
add_gks_workstation_test(x11 GKS.X11Workstation)
