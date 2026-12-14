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
    whoami.cpp
    file_name.cpp
    find_cell.cpp
    find_file.cpp
    find_vect.cpp
    gisdbase.cpp
    legal_name.cpp
    location.cpp
    mapset.cpp
    mapset_msc.cpp
    mapset_nme.cpp
    nme_in_mps.cpp
    ask.cpp
    copy.cpp
    gets.cpp
    index.cpp
    list.cpp
    parser.cpp
    yes.cpp
    zero.cpp)
target_include_directories(grass-gis
    PRIVATE "${PROJECT_BINARY_DIR}/include"
    PUBLIC "${PROJECT_SOURCE_DIR}/src/include")
target_compile_definitions(grass-gis PRIVATE USE_NLS=0)
target_folder(grass-gis "Libraries")
