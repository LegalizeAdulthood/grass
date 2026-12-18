cmake_minimum_required(VERSION 3.25...3.31)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_LIST_DIR}/cmake")
include(misc_target)
include(set_cxx_standard)
include(target_folder)
include(vs_startup_project)

set_cxx_standard(17)

set(GRASS_PROJECT_NAME "GRASS" CACHE STRING "Default project name for IDEs")
function(grass_vcpkg_option name description default feature)
    option("${name}" "${description}" "${default}")
    if(${name})
        list(APPEND VCPKG_MANIFEST_FEATURES "${feature}")
        set(VCPKG_MANIFEST_FEATURES "${VCPKG_MANIFEST_FEATURES}" PARENT_SCOPE)
    endif()
endfunction()

grass_vcpkg_option(GRASS_BUILD_FREETYPE "Draw FreeType text in the display monitor" ON freetype)

grass_vcpkg_option(GRASS_BUILD_GDAL "Build the GDAL raster import and export commands" ON gdal)

grass_vcpkg_option(GRASS_ENABLE_NLS "Translate GIS messages with gettext" ON nls)

grass_vcpkg_option(GRASS_BUILD_NVIZ "Build the NVIZ OpenGL terrain viewer" ON nviz)

grass_vcpkg_option(GRASS_BUILD_ODBC "Build the ODBC database driver" ON odbc)

grass_vcpkg_option(GRASS_BUILD_FFTW "Build Fourier transform support" ON fftw)

grass_vcpkg_option(GRASS_BUILD_LINALG "Build the BLAS and LAPACK matrix wrappers" ON linalg)

grass_vcpkg_option(GRASS_BUILD_RASTER_SHAPE "Build Shapefile raster import" ON raster-shape)

grass_vcpkg_option(GRASS_BUILD_VECTOR_SHAPE "Build Shapelib interchange commands" ON vector-shape)

grass_vcpkg_option(GRASS_BUILD_RASTER_TIFF "Build TIFF raster import and export" ON raster-tiff)

grass_vcpkg_option(GRASS_BUILD_RASTER_PNG "Build PNG raster import and export" ON raster-png)

grass_vcpkg_option(GRASS_BUILD_PNG_DRIVER "Build the legacy PNG workstation driver" OFF png-driver)

grass_vcpkg_option(GRASS_BUILD_XDRIVER "Build the legacy X11 workstation driver" OFF xdriver)

grass_vcpkg_option(GRASS_BUILD_READLINE "Enable line editing in the map calculator" ON readline)

project("${GRASS_PROJECT_NAME}" LANGUAGES C CXX)

include(GrassInstall)
include(HostParsers)
include(CTest)

find_package(GKS 1 CONFIG REQUIRED)

set(version_file "${PROJECT_SOURCE_DIR}/src/CMD/VERSION")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${version_file}")
file(STRINGS "${version_file}" grass_version_lines LIMIT_COUNT 3)
list(LENGTH grass_version_lines grass_version_count)
if(grass_version_count LESS 2)
    message(FATAL_ERROR "src/CMD/VERSION requires a version and a date")
endif()
list(GET grass_version_lines 0 VERSION_NUMBER)
list(GET grass_version_lines 1 VERSION_DATE)
set(VERSION_UPDATE_PKG "")
if(grass_version_count GREATER 2)
    list(GET grass_version_lines 2 VERSION_UPDATE_PKG)
endif()

add_subdirectory(src)
add_subdirectory(src.contrib)
add_subdirectory(html)
if(GRASS_ENABLE_NLS)
    add_subdirectory(locale)
endif()

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()

install(FILES COPYING DESTINATION . COMPONENT session-launcher)
set(CPACK_PACKAGE_NAME "GRASS")
set(CPACK_PACKAGE_VERSION "${VERSION_NUMBER}")
set(CPACK_RESOURCE_FILE_LICENSE "${PROJECT_SOURCE_DIR}/COPYING")
set(CPACK_GENERATOR "ZIP;TGZ")
include(CPack)

misc_target(FILES
    "CMakePresets.json"
    "README")
misc_group_sources("CMake Scripts" FILES
    "cmake/GrassInstall.cmake"
    "cmake/GrassPlatformFeatures.cmake"
    "cmake/HostParsers.cmake"
    "cmake/misc_target.cmake"
    "cmake/set_cxx_standard.cmake"
    "cmake/target_folder.cmake"
    "cmake/vs_startup_project.cmake")
misc_group_sources("Git" FILES
    ".gitignore")
