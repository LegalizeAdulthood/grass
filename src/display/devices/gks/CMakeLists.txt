add_executable(grass-monitor-gks workstation.cpp)
target_link_libraries(grass-monitor-gks PRIVATE grass-monitor-driver GKS::gks GKS::gks-error)
set_target_properties(grass-monitor-gks PROPERTIES
    OUTPUT_NAME GKS
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/driver$<0:>")
target_folder(grass-monitor-gks "Display/Devices")

get_target_property(gks_include_dirs GKS::gks INTERFACE_INCLUDE_DIRECTORIES)
find_file(gks_config_header gks/config.h
    PATHS ${gks_include_dirs} NO_DEFAULT_PATH NO_CACHE REQUIRED)
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${gks_config_header}")
file(STRINGS "${gks_config_header}" gks_features REGEX "^#define GKS_(WIN32|X11)$")

set(GRASS_GKS_WIN32_ENTRY "")
if("#define GKS_WIN32" IN_LIST gks_features AND USE_MONITOR_NAMED_PIPES)
    set(GRASS_GKS_WIN32_ENTRY
        "gks-win32:driver/GKS:GKS Win32 GDI workstation:win32::none\n")
    target_link_libraries(grass-monitor-gks PRIVATE comctl32)
endif()

set(GRASS_GKS_X11_ENTRY "")
if("#define GKS_X11" IN_LIST gks_features AND USE_G_SOCKS)
    find_package(X11 REQUIRED)
    set(GRASS_GKS_X11_ENTRY
        "gks-x11:driver/GKS:GKS X11 workstation:x11::none\n")
    target_link_libraries(grass-monitor-gks PRIVATE X11::X11)
endif()

set(GRASS_LEGACY_X11_ENTRY "")
if(TARGET grass-monitor-xdriver)
    set(GRASS_LEGACY_X11_ENTRY
        "legacy-x11:driver/XDRIVER:Legacy X11 workstation:unused::none\n")
endif()

set(GRASS_LEGACY_PNG_ENTRY "")
if(TARGET grass-monitor-png)
    set(GRASS_LEGACY_PNG_ENTRY
        "legacy-png:driver/PNG:Legacy PNG driver:unused::none\n")
endif()

set(GRASS_CELL_ENTRY "")
if(TARGET grass-monitor-cell)
    set(GRASS_CELL_ENTRY "CELL:driver/CELL:Create GRASS raster map:unused::none\n")
endif()

set(GRASS_HTMLMAP_ENTRY "")
if(TARGET grass-monitor-htmlmap)
    set(GRASS_HTMLMAP_ENTRY "HTMLMAP:driver/HTMLMAP:Create HTML image map:unused::none\n")
endif()

configure_file(monitorcap.in "${PROJECT_BINARY_DIR}/etc/monitorcap" @ONLY)
grass_install_runtime(driver gks-monitor grass-monitor-gks)
install(FILES "${PROJECT_BINARY_DIR}/etc/monitorcap" DESTINATION etc COMPONENT gks-monitor)
