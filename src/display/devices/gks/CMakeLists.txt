add_executable(grass-monitor-gks workstation.cpp)
target_link_libraries(grass-monitor-gks PRIVATE grass-monitor-driver GKS::gks GKS::gks-error)
set_target_properties(grass-monitor-gks PROPERTIES
    OUTPUT_NAME GKS
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/driver$<0:>")
target_folder(grass-monitor-gks "Display/Devices")

include(CheckCXXSourceCompiles)
get_target_property(CMAKE_REQUIRED_INCLUDES GKS::gks INTERFACE_INCLUDE_DIRECTORIES)
check_cxx_source_compiles("
    #include <gks/config.h>
    #ifndef GKS_WIN32
    #error GKS Win32 is unavailable
    #endif
    int main() {}" GRASS_GKS_HAS_WIN32)
unset(CMAKE_REQUIRED_INCLUDES)
set(GRASS_GKS_WIN32_ENTRY "")
if(GRASS_GKS_HAS_WIN32 AND USE_MONITOR_NAMED_PIPES)
    set(GRASS_GKS_WIN32_ENTRY
        "gks-win32:driver/GKS:GKS Win32 GDI workstation:win32::none\n")
    target_link_libraries(grass-monitor-gks PRIVATE comctl32)
endif()

configure_file(monitorcap.in "${PROJECT_BINARY_DIR}/etc/monitorcap" @ONLY)
install(TARGETS grass-monitor-gks RUNTIME DESTINATION driver COMPONENT gks-monitor)
install(FILES "${PROJECT_BINARY_DIR}/etc/monitorcap" DESTINATION etc COMPONENT gks-monitor)
