include("${CMAKE_CURRENT_LIST_DIR}/../private/VectorInterchange.cmake")
add_vector_interchange(grass-v-import v.import import_vect.cpp)
add_dependencies(grass-v-import grass-v-in-dlg grass-v-in-ascii grass-v-support)
