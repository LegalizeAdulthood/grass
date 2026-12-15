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
if(GRASS_BUILD_FFTW)
    find_package(FFTW3 CONFIG REQUIRED)
    target_sources(grass-gmath PRIVATE del2g.cpp fft.cpp)
    target_link_libraries(grass-gmath PRIVATE FFTW3::fftw3)
endif()
target_include_directories(grass-gmath
    PUBLIC "${PROJECT_SOURCE_DIR}/src/include" "${PROJECT_BINARY_DIR}/include")
target_link_libraries(grass-gmath PRIVATE grass-gis)
target_folder(grass-gmath "Libraries")
