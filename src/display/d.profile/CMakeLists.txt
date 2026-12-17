add_library(grass-display-profile-data STATIC DumpProfile.cpp ExtractProf.cpp InitProfile.cpp utils.cpp)
target_link_libraries(grass-display-profile-data PRIVATE grass-gis)
target_folder(grass-display-profile-data "Display")

add_executable(grass-d-profile DrawText.cpp PlotProfile.cpp Range.cpp What.cpp bnw_line.cpp main.cpp)
target_link_libraries(grass-d-profile PRIVATE
    grass-display-profile-data grass-d grass-display grass-raster grass-gis)
target_compile_definitions(grass-d-profile PRIVATE USE_OLD_CODE)
set_target_properties(grass-d-profile PROPERTIES
    OUTPUT_NAME d.profile
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-profile "Display")
