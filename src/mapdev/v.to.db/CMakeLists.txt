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
