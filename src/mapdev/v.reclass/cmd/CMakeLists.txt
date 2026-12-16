add_library(grass-vector-reclass-rules STATIC parse.cpp)
target_link_libraries(grass-vector-reclass-rules PRIVATE grass-gis)
target_folder(grass-vector-reclass-rules "Vector")

add_library(grass-vector-reclass-geometry STATIC geometry.cpp)
target_link_libraries(grass-vector-reclass-geometry PRIVATE
    grass-vector-reclass-rules grass-vect32 grass-dig-atts grass-gis)
target_folder(grass-vector-reclass-geometry "Vector")
