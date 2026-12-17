include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")
add_executable(grass-i-group-inter main.cpp)
target_link_libraries(grass-i-group-inter PRIVATE grass-imagery grass-vask grass-gis)
target_process_features(grass-i-group-inter)
add_dependencies(grass-i-group-inter grass-imagery-group-colors
    grass-imagery-group-title grass-imagery-edit-group grass-imagery-subgroup)
set_target_properties(grass-i-group-inter PROPERTIES
    OUTPUT_NAME i.group
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-i-group-inter "Imagery/Groups")
