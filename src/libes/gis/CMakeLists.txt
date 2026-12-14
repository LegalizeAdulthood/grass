add_library(grass-gis STATIC
    alloc.cpp
    env.cpp
    error.cpp
    getl.cpp
    gisbase.cpp
    home.cpp
    popen.cpp
    progrm_nme.cpp
    store.cpp
    strip.cpp
    whoami.cpp)
target_include_directories(grass-gis PUBLIC "${PROJECT_SOURCE_DIR}/src/include")
target_compile_definitions(grass-gis PRIVATE USE_NLS=0)
target_folder(grass-gis "Libraries")
