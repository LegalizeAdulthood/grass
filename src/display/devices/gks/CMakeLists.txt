add_executable(grass-monitor-gks workstation.cpp)
target_link_libraries(grass-monitor-gks PRIVATE grass-monitor-driver GKS::gks GKS::gks-error)
set_target_properties(grass-monitor-gks PROPERTIES
    OUTPUT_NAME GKS
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/driver$<0:>")
target_folder(grass-monitor-gks "Display/Devices")

configure_file(monitorcap.in "${PROJECT_BINARY_DIR}/etc/monitorcap" @ONLY)
install(TARGETS grass-monitor-gks RUNTIME DESTINATION driver COMPONENT gks-monitor)
install(FILES "${PROJECT_BINARY_DIR}/etc/monitorcap" DESTINATION etc COMPONENT gks-monitor)
