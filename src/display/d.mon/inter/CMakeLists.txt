add_executable(grass-d-mon-interactive main.cpp ../process.cpp)
target_include_directories(grass-d-mon-interactive PRIVATE ..
    "${PROJECT_BINARY_DIR}/include" "${PROJECT_SOURCE_DIR}/src/general/private")
target_link_libraries(grass-d-mon-interactive PRIVATE grass-gis)
set_target_properties(grass-d-mon-interactive PROPERTIES OUTPUT_NAME d.mon)
target_folder(grass-d-mon-interactive "Display/Monitor")
