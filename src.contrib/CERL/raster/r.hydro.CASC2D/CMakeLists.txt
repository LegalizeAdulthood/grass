add_library(grass-casc2d-rain STATIC read_gage_file.cpp rain_thiessen.cpp rain_sq_dis.cpp state.cpp)
target_link_libraries(grass-casc2d-rain PRIVATE grass-gis grass-gmath)
target_folder(grass-casc2d-rain "Contributed")

add_library(grass-casc2d-soil STATIC inf_nodist.cpp inf_redist.cpp intercep.cpp)
target_link_libraries(grass-casc2d-soil PRIVATE grass-gis grass-gmath)
target_folder(grass-casc2d-soil "Contributed")

add_library(grass-casc2d-surface STATIC ov_flow.cpp ov_lake.cpp ch_flow.cpp ch_depth.cpp)
target_link_libraries(grass-casc2d-surface PRIVATE grass-gis grass-gmath)
target_folder(grass-casc2d-surface "Contributed")

add_library(grass-casc2d-geometry STATIC im_section.cpp im_norm_calc.cpp im_read_table.cpp)
target_link_libraries(grass-casc2d-geometry PRIVATE grass-gis grass-gmath)
target_folder(grass-casc2d-geometry "Contributed")

add_library(grass-casc2d-conditions STATIC im_coeff.cpp im_dsyot.cpp im_usqot.cpp im_weir_coeff.cpp im_spill.cpp im_reservoir.cpp im_dsqoy.cpp im_ddsqoy.cpp)
target_link_libraries(grass-casc2d-conditions PRIVATE grass-gis grass-gmath)
target_folder(grass-casc2d-conditions "Contributed")

add_library(grass-casc2d-implicit STATIC im_flow_route.cpp im_read_input.cpp)
target_link_libraries(grass-casc2d-implicit PRIVATE grass-gis grass-gmath)
target_folder(grass-casc2d-implicit "Contributed")

add_library(grass-casc2d-output STATIC write_files.cpp crash.cpp)
target_link_libraries(grass-casc2d-output PRIVATE grass-gis grass-gmath)
target_folder(grass-casc2d-output "Contributed")

add_executable(grass-r-hydro-casc2d CASC2D.cpp)
target_link_libraries(grass-r-hydro-casc2d PRIVATE
    grass-casc2d-output grass-casc2d-implicit grass-casc2d-conditions
    grass-casc2d-geometry grass-casc2d-surface grass-casc2d-soil
    grass-casc2d-rain grass-gmath grass-gis)
set_target_properties(grass-r-hydro-casc2d PROPERTIES
    OUTPUT_NAME r.hydro.CASC2D
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-hydro-casc2d "Contributed")

grass_install_commands(contributed-raster grass-r-hydro-casc2d)
