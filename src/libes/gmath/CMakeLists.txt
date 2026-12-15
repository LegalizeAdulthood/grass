include(CheckCXXSymbolExists)
check_cxx_symbol_exists(drand48 stdlib.h HAVE_DRAND48)

add_library(grass-gmath STATIC
    brent.cpp
    dalloc.cpp
    eigen.cpp
    eigen_tools.cpp
    gauss.cpp
    getg.cpp
    ialloc.cpp
    jacobi.cpp
    lu.cpp
    max_pow2.cpp
    mult.cpp
    rand1.cpp
    svd.cpp)
if(HAVE_DRAND48)
    target_compile_definitions(grass-gmath PRIVATE HAVE_DRAND48)
endif()
target_include_directories(grass-gmath
    PUBLIC "${PROJECT_SOURCE_DIR}/src/include" "${PROJECT_BINARY_DIR}/include")
target_link_libraries(grass-gmath PRIVATE grass-gis)
target_folder(grass-gmath "Libraries")
