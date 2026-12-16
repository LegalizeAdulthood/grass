include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")
add_executable(grass-v-in-tig-lndmk
    areas.cpp cats_stuff.cpp cmd_parse.cpp commands.cpp coords.cpp info_type.cpp
    lines.cpp main.cpp match_text.cpp parse_input.cpp points.cpp tig_control.cpp
    tig_record.cpp)
target_process_features(grass-v-in-tig-lndmk)
target_include_directories(grass-v-in-tig-lndmk PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private" "${PROJECT_BINARY_DIR}/include")
target_link_libraries(grass-v-in-tig-lndmk PRIVATE
    grass-vect32 grass-coorcnv grass-gis grass-vask grass-datetime grass-dig-atts)
add_dependencies(grass-v-in-tig-lndmk grass-v-in-tig-basic grass-v-build)
if(CMAKE_CONFIGURATION_TYPES)
    target_compile_definitions(grass-v-in-tig-lndmk PRIVATE
        GRASS_COMMAND_BUILD_DIRECTORY="cmd/$<CONFIG>")
else()
    target_compile_definitions(grass-v-in-tig-lndmk PRIVATE
        GRASS_COMMAND_BUILD_DIRECTORY="cmd")
endif()
set_target_properties(grass-v-in-tig-lndmk PROPERTIES
    OUTPUT_NAME v.in.tig.lndmk
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-in-tig-lndmk "Vector")
