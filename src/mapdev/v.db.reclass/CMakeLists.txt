add_executable(grass-v-db-reclass main.cpp)
target_include_directories(grass-v-db-reclass PRIVATE "../v.reclass/cmd")
target_link_libraries(grass-v-db-reclass PRIVATE
    grass-vector-reclass-geometry grass-dbmi grass-vect32 grass-gis)
set_target_properties(grass-v-db-reclass PROPERTIES
    OUTPUT_NAME v.db.reclass
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-db-reclass "Vector")
