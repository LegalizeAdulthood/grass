include("${CMAKE_CURRENT_LIST_DIR}/../private/VectorInterchange.cmake")
add_vector_interchange(grass-v-export v.export exp_vect.cpp)
add_dependencies(grass-v-export
    grass-v-out-ascii grass-v-out-dlg-scs grass-v-out-gef grass-v-out-arc grass-v-out-dxf)
