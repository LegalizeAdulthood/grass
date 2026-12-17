add_executable(grass-d-mon-interactive main.cpp)
target_link_libraries(grass-d-mon-interactive PRIVATE grass-gis grass-monitor-process)
set_target_properties(grass-d-mon-interactive PROPERTIES OUTPUT_NAME d.mon)
target_folder(grass-d-mon-interactive "Display/Monitor")
