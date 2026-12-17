cmake_minimum_required(VERSION 3.25...3.31)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_LIST_DIR}/cmake")
include(misc_target)
include(set_cxx_standard)
include(target_folder)
include(vs_startup_project)

set_cxx_standard(17)

set(GRASS_PROJECT_NAME "GRASS" CACHE STRING "Default project name for IDEs")
option(GRASS_BUILD_GDAL "Build the GDAL raster importer" ON)
if(GRASS_BUILD_GDAL)
    list(APPEND VCPKG_MANIFEST_FEATURES gdal)
endif()

option(GRASS_BUILD_ODBC "Build the ODBC database driver" ON)
if(GRASS_BUILD_ODBC)
    list(APPEND VCPKG_MANIFEST_FEATURES odbc)
endif()

option(GRASS_BUILD_FFTW "Build Fourier transform support" OFF)
if(GRASS_BUILD_FFTW)
    list(APPEND VCPKG_MANIFEST_FEATURES fftw)
endif()

option(GRASS_BUILD_LINALG "Build the BLAS and LAPACK matrix wrappers" OFF)
if(GRASS_BUILD_LINALG)
    list(APPEND VCPKG_MANIFEST_FEATURES linalg)
endif()

option(GRASS_BUILD_RASTER_SHAPE "Build Shapefile raster import" OFF)
if(GRASS_BUILD_RASTER_SHAPE)
    list(APPEND VCPKG_MANIFEST_FEATURES raster-shape)
endif()

option(GRASS_BUILD_VECTOR_SHAPE "Build Shapelib interchange commands" ON)
if(GRASS_BUILD_VECTOR_SHAPE)
    list(APPEND VCPKG_MANIFEST_FEATURES vector-shape)
endif()

option(GRASS_BUILD_RASTER_TIFF "Build TIFF raster import and export" OFF)
if(GRASS_BUILD_RASTER_TIFF)
    list(APPEND VCPKG_MANIFEST_FEATURES raster-tiff)
endif()

option(GRASS_BUILD_RASTER_PNG "Build PNG raster import and export" OFF)
if(GRASS_BUILD_RASTER_PNG)
    list(APPEND VCPKG_MANIFEST_FEATURES raster-png)
endif()

option(GRASS_BUILD_PNG_DRIVER "Build the legacy PNG workstation driver" OFF)
if(GRASS_BUILD_PNG_DRIVER)
    list(APPEND VCPKG_MANIFEST_FEATURES png-driver)
endif()

option(GRASS_BUILD_XDRIVER "Build the legacy X11 workstation driver" OFF)
if(GRASS_BUILD_XDRIVER)
    list(APPEND VCPKG_MANIFEST_FEATURES xdriver)
endif()

option(GRASS_BUILD_READLINE "Enable line editing in the map calculator" OFF)
if(GRASS_BUILD_READLINE)
    list(APPEND VCPKG_MANIFEST_FEATURES readline)
endif()

project("${GRASS_PROJECT_NAME}" LANGUAGES C CXX)

include(HostParsers)
include(CTest)

find_package(GKS 1 CONFIG REQUIRED)

add_subdirectory(src)
add_subdirectory(src.contrib)
add_subdirectory(tools)

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()

misc_target(FILES
    "CMakePresets.json"
    "README")
misc_group_sources("CMake Scripts" FILES
    "cmake/GrassPlatformFeatures.cmake"
    "cmake/HostParsers.cmake"
    "cmake/misc_target.cmake"
    "cmake/set_cxx_standard.cmake"
    "cmake/target_folder.cmake"
    "cmake/vs_startup_project.cmake")
misc_group_sources("Git" FILES
    ".gitignore")
