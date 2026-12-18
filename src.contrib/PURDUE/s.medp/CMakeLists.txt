add_library(grass-median-polish STATIC medpolish.cpp iteration.cpp myprint.cpp)
target_link_libraries(grass-median-polish PRIVATE grass-gis)
target_folder(grass-median-polish "Contributed")

add_executable(grass-s-medp main.cpp examine.cpp handle.cpp readsites.cpp cats_att.cpp init_head.cpp points.cpp georesid.cpp report.cpp)
target_link_libraries(grass-s-medp PRIVATE grass-median-polish grass-vect32 grass-dig-atts grass-gis)
target_include_directories(grass-s-medp PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-s-medp PROPERTIES
    OUTPUT_NAME s.medp
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-s-medp "Contributed")

grass_install_commands(contributed-utilities grass-s-medp)
