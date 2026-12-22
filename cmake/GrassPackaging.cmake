set(CPACK_PACKAGE_NAME "GRASS")
set(CPACK_PACKAGE_VENDOR "GRASS Development Team")
set(CPACK_PACKAGE_VERSION "${VERSION_NUMBER}")
set(CPACK_VERBATIM_VARIABLES YES)

# Install components share app-local runtime files in the same prefix.
set(CPACK_MONOLITHIC_INSTALL ON)

set(package_platform "${CMAKE_SYSTEM_NAME}")
set(package_arch "${CMAKE_SYSTEM_PROCESSOR}")
if(WIN32 AND CMAKE_CXX_COMPILER_ARCHITECTURE_ID)
    set(package_arch "${CMAKE_CXX_COMPILER_ARCHITECTURE_ID}")
elseif(APPLE)
    set(package_platform "macOS")
    if(CMAKE_OSX_ARCHITECTURES)
        list(LENGTH CMAKE_OSX_ARCHITECTURES architecture_count)
        if(architecture_count GREATER 1)
            set(package_arch "universal")
        else()
            set(package_arch "${CMAKE_OSX_ARCHITECTURES}")
        endif()
    endif()
endif()

string(TOLOWER "${package_arch}" package_arch)
if(package_arch MATCHES "^(amd64|x86_64)$")
    set(package_arch "x64")
elseif(package_arch STREQUAL "aarch64")
    set(package_arch "arm64")
elseif(package_arch MATCHES "^i[3-6]86$")
    set(package_arch "x86")
endif()
set(CPACK_PACKAGE_FILE_NAME "grass-${package_platform}-${package_arch}")

install(FILES COPYING DESTINATION . COMPONENT session-launcher)
configure_file("${PROJECT_SOURCE_DIR}/COPYING"
    "${PROJECT_BINARY_DIR}/grass-license.txt" COPYONLY)
set(CPACK_RESOURCE_FILE_LICENSE "${PROJECT_BINARY_DIR}/grass-license.txt")

if(WIN32)
    set(CPACK_GENERATOR ZIP WIX)
    set(CPACK_PACKAGE_INSTALL_DIRECTORY "GRASS")
    set(CPACK_WIX_VERSION 4)
    set(CPACK_WIX_INSTALL_SCOPE perMachine)
    set(CPACK_WIX_ARCHITECTURE "${package_arch}")
    set(CPACK_WIX_UPGRADE_GUID "C24AFDC7-989F-4ED0-8CED-019B546BD39A")

    # Windows Installer requires a numeric version without the CVS suffix.
    string(REGEX MATCH "^[0-9]+\\.[0-9]+(\\.[0-9]+)?"
        CPACK_PACKAGE_VERSION "${VERSION_NUMBER}")
    if(CPACK_PACKAGE_VERSION MATCHES "^[0-9]+\\.[0-9]+$")
        string(APPEND CPACK_PACKAGE_VERSION ".0")
    endif()

    set(CMAKE_INSTALL_SYSTEM_RUNTIME_COMPONENT session-launcher)
    include(InstallRequiredSystemLibraries)
else()
    set(CPACK_GENERATOR TGZ)
endif()

include(CPack)
