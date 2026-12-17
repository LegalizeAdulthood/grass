include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")
add_executable(grass-i-target-inter main.cpp)
target_link_libraries(grass-i-target-inter PRIVATE grass-imagery grass-gis)
target_process_features(grass-i-target-inter)
add_dependencies(grass-i-target-inter grass-photo-target)
set_target_properties(grass-i-target-inter PROPERTIES
    OUTPUT_NAME i.target
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-i-target-inter "Imagery/Interactive")
