add_library(grass-vector-reclass-rules STATIC parse.cpp)
target_link_libraries(grass-vector-reclass-rules PRIVATE grass-gis)
target_folder(grass-vector-reclass-rules "Vector")
