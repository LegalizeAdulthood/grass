add_library(grass-d-3d-render OBJECT
    check_opt.cpp clip.cpp draw_face.cpp get_range.cpp get_row.cpp sigint.cpp
    threed.cpp transform.cpp)
target_link_libraries(grass-d-3d-render PRIVATE
    grass-d grass-display grass-raster grass-gis)
target_folder(grass-d-3d-render "Display")

add_executable(grass-d-3d Dmain.cpp command.cpp)
target_link_libraries(grass-d-3d PRIVATE
    grass-d-3d-render grass-d grass-display grass-raster grass-gis)
set_target_properties(grass-d-3d PROPERTIES
    OUTPUT_NAME d.3d
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-3d "Display")
grass_install_commands(gks-monitor grass-d-3d)

if(TARGET grass-vask)
    add_executable(grass-d-3d-inter main.cpp get_inputs.cpp)
    target_link_libraries(grass-d-3d-inter PRIVATE
        grass-d-3d-render grass-d grass-display grass-raster grass-gis grass-vask)
    set_target_properties(grass-d-3d-inter PROPERTIES
        OUTPUT_NAME d.3d
        RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
    target_folder(grass-d-3d-inter "Display")
    grass_install_interactive(gks-monitor grass-d-3d-inter)
endif()
