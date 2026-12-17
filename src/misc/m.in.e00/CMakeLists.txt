add_library(grass-e00-reader OBJECT e00read.cpp)
target_link_libraries(grass-e00-reader PRIVATE grass-gis)
target_folder(grass-e00-reader "Miscellaneous")

include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")
add_executable(grass-m-in-e00
    main.cpp info.cpp raster.cpp projection.cpp label.cpp vector.cpp)
target_link_libraries(grass-m-in-e00 PRIVATE grass-e00-reader grass-vect32 grass-vask grass-gis)
target_process_features(grass-m-in-e00)
target_compile_definitions(grass-m-in-e00 PRIVATE
    GRASS_E00_COMMAND_DIRECTORY="cmd$<$<BOOL:${CMAKE_CONFIGURATION_TYPES}>:/$<CONFIG>>")
add_dependencies(grass-m-in-e00 grass-v-support)
set_target_properties(grass-m-in-e00 PROPERTIES
    OUTPUT_NAME m.in.e00
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-m-in-e00 "Miscellaneous")
