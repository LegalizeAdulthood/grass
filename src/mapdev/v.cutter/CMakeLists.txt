add_library(grass-vector-clip-storage OBJECT
    alloc.cpp array.cpp bbox.cpp mod.cpp sort.cpp theta.cpp tools.cpp)
target_link_libraries(grass-vector-clip-storage PRIVATE grass-gis grass-vect32 grass-linkm)
target_folder(grass-vector-clip-storage "Vector")

add_library(grass-vector-clip-primitives OBJECT
    dump.cpp intersect.cpp linecros.cpp linepnts.cpp point.cpp poly.cpp
    readline.cpp vertex.cpp)
target_link_libraries(grass-vector-clip-primitives PRIVATE
    grass-vector-clip-storage grass-gis grass-vect32)
target_folder(grass-vector-clip-primitives "Vector")

add_library(grass-vector-clip-tables OBJECT init.cpp lsort.cpp ltable.cpp table.cpp)
target_link_libraries(grass-vector-clip-tables PRIVATE
    grass-vector-clip-primitives grass-vector-clip-storage
    grass-gis grass-vect32 grass-linkm grass-bitmap)
target_folder(grass-vector-clip-tables "Vector")

add_library(grass-vector-clip-output OBJECT
    area.cpp build.cpp interior.cpp interline.cpp label.cpp lbuild.cpp
    linecent.cpp write.cpp)
target_link_libraries(grass-vector-clip-output PRIVATE
    grass-vector-clip-tables grass-vector-clip-primitives grass-vector-clip-storage
    grass-gis grass-vect32 grass-dig-atts grass-bitmap)
target_folder(grass-vector-clip-output "Vector")

include("${PROJECT_SOURCE_DIR}/src/mapdev/private/VectorInterchange.cmake")
add_executable(grass-v-cutter main.cpp parse.cpp)
target_vector_interchange(grass-v-cutter)
target_link_libraries(grass-v-cutter PRIVATE
    grass-vector-clip-output grass-vector-clip-tables
    grass-vector-clip-primitives grass-vector-clip-storage
    grass-gis grass-vect32 grass-linkm grass-dig-atts grass-bitmap)
add_dependencies(grass-v-cutter grass-v-support)
set_target_properties(grass-v-cutter PROPERTIES
    OUTPUT_NAME v.cutter
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-cutter "Vector")
