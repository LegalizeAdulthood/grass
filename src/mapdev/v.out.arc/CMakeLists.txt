add_executable(grass-v-out-arc
    main.cpp writ_a_lines.cpp write.cpp write_areas.cpp write_lines.cpp)
target_link_libraries(grass-v-out-arc PRIVATE
    grass-vect32 grass-dig-atts grass-gis)
set_target_properties(grass-v-out-arc PROPERTIES
    OUTPUT_NAME v.out.arc
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-out-arc "Vector")
