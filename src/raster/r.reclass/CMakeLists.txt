add_library(grass-r-reclass-rules STATIC
    cmd/add_rule.cpp
    cmd/parse.cpp
    cmd/range.cpp
    cmd/reclass.cpp)
target_link_libraries(grass-r-reclass-rules PUBLIC grass-gis)
target_folder(grass-r-reclass-rules "Raster")

add_subdirectory(cmd)
add_subdirectory(inter)
