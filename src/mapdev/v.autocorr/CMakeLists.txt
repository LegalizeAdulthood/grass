add_library(grass-vector-polygon-adjacency STATIC polygon_adjacency.cpp)
target_link_libraries(grass-vector-polygon-adjacency PRIVATE grass-vect32 grass-gis)
target_folder(grass-vector-polygon-adjacency "Vector")

add_library(grass-spatial-statistics STATIC spatial_statistics.cpp)
target_link_libraries(grass-spatial-statistics PRIVATE grass-vect32 grass-gis)
target_folder(grass-spatial-statistics "Vector")

add_library(grass-spatial-hypothesis STATIC spatial_hypothesis.cpp)
target_link_libraries(grass-spatial-hypothesis PUBLIC grass-spatial-statistics
    PRIVATE grass-vect32 grass-gis)
target_folder(grass-spatial-hypothesis "Vector")

add_executable(grass-v-autocorr main.cpp)
target_link_libraries(grass-v-autocorr PRIVATE
    grass-vector-polygon-adjacency grass-spatial-hypothesis
    grass-spatial-statistics grass-vect32 grass-gis)
set_target_properties(grass-v-autocorr PROPERTIES
    OUTPUT_NAME v.autocorr
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-autocorr "Vector")
