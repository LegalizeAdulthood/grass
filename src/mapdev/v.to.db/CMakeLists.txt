add_library(grass-vector-measurements STATIC measurements.cpp)
target_link_libraries(grass-vector-measurements PRIVATE grass-vect32 grass-gis)
target_folder(grass-vector-measurements "Vector")

add_library(grass-vector-measurement-output STATIC measurement_output.cpp)
target_link_libraries(grass-vector-measurement-output PUBLIC grass-vector-measurements
    PRIVATE grass-gis grass-vect32)
target_folder(grass-vector-measurement-output "Vector")

add_library(grass-vector-measurement-database STATIC measurement_database.cpp)
target_link_libraries(grass-vector-measurement-database PUBLIC
    grass-vector-measurement-output PRIVATE grass-dbmi grass-gis grass-vect32)
target_folder(grass-vector-measurement-database "Vector")

add_executable(grass-v-to-db main.cpp)
target_link_libraries(grass-v-to-db PRIVATE
    grass-vector-measurement-database grass-vector-measurement-output
    grass-vector-measurements grass-vect32 grass-dbmi grass-gis)
if(TARGET grass-dbmi-odbc)
    add_dependencies(grass-v-to-db grass-dbmi-odbc)
endif()
set_target_properties(grass-v-to-db PROPERTIES
    OUTPUT_NAME v.to.db
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-to-db "Vector")
