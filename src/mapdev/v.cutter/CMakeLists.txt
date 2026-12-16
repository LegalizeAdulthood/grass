add_library(grass-vector-clip-storage STATIC
    alloc.cpp array.cpp bbox.cpp mod.cpp sort.cpp theta.cpp tools.cpp)
target_link_libraries(grass-vector-clip-storage PRIVATE grass-gis grass-vect32 grass-linkm)
target_folder(grass-vector-clip-storage "Vector")

add_library(grass-vector-clip-primitives STATIC
    dump.cpp intersect.cpp linecros.cpp linepnts.cpp point.cpp poly.cpp
    readline.cpp vertex.cpp)
target_link_libraries(grass-vector-clip-primitives PRIVATE
    grass-vector-clip-storage grass-gis grass-vect32)
target_folder(grass-vector-clip-primitives "Vector")

add_library(grass-vector-clip-tables STATIC init.cpp lsort.cpp ltable.cpp table.cpp)
target_link_libraries(grass-vector-clip-tables PRIVATE
    grass-vector-clip-primitives grass-vector-clip-storage
    grass-gis grass-vect32 grass-linkm grass-bitmap)
target_folder(grass-vector-clip-tables "Vector")

add_library(grass-vector-clip-output STATIC
    area.cpp build.cpp interior.cpp interline.cpp label.cpp lbuild.cpp
    linecent.cpp write.cpp)
target_link_libraries(grass-vector-clip-output PRIVATE
    grass-vector-clip-tables grass-vector-clip-primitives grass-vector-clip-storage
    grass-gis grass-vect32 grass-dig-atts grass-bitmap)
target_folder(grass-vector-clip-output "Vector")
