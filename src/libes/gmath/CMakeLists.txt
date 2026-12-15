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
if(GRASS_BUILD_LINALG)
    set(BLA_SIZEOF_INTEGER 4)
    find_package(BLAS REQUIRED)
    find_package(LAPACK REQUIRED)

    include(CMakePushCheckState)
    cmake_push_check_state(RESET)
    set(CMAKE_REQUIRED_LIBRARIES BLAS::BLAS)
    find_path(CBLAS_INCLUDE_DIR NAMES cblas.h PATH_SUFFIXES openblas)
    if(CBLAS_INCLUDE_DIR)
        set(CMAKE_REQUIRED_INCLUDES "${CBLAS_INCLUDE_DIR}")
    endif()
    check_cxx_symbol_exists(cblas_dgemm cblas.h HAVE_CBLAS_H)
    if(HAVE_CBLAS_H)
        target_compile_definitions(grass-gmath PRIVATE HAVE_CBLAS_H)
        if(CBLAS_INCLUDE_DIR)
            target_include_directories(grass-gmath PRIVATE "${CBLAS_INCLUDE_DIR}")
        endif()
    else()
        check_cxx_symbol_exists(
            cblas_dgemm Accelerate/Accelerate.h HAVE_ACCELERATE_CBLAS)
        if(NOT HAVE_ACCELERATE_CBLAS)
            message(FATAL_ERROR "The BLAS provider must expose the CBLAS interface")
        endif()
    endif()
    cmake_pop_check_state()

    target_sources(grass-gmath PRIVATE la.cpp)
    target_compile_definitions(grass-gmath PUBLIC HAVE_BLAS_LAPACK)
    target_link_libraries(grass-gmath PRIVATE LAPACK::LAPACK BLAS::BLAS)
endif()
target_include_directories(grass-gmath
    PUBLIC "${PROJECT_SOURCE_DIR}/src/include" "${PROJECT_BINARY_DIR}/include")
target_link_libraries(grass-gmath PRIVATE grass-gis)
target_folder(grass-gmath "Libraries")
