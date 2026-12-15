add_library(grass-coorcnv STATIC
    datum.cpp
    format_ll.cpp
    geocen1.cpp
    geocen2.cpp
    molodens.cpp
    scan_ll.cpp
    spheroid.cpp
    tm.cpp
    utm.cpp)
target_include_directories(grass-coorcnv PUBLIC "${PROJECT_SOURCE_DIR}/src/include")
target_link_libraries(grass-coorcnv PRIVATE grass-gis)
target_folder(grass-coorcnv "Libraries")
