add_library(grass-sites-perturb-generators STATIC
    fische.cpp
    myrng.cpp
    normal00.cpp
    normalen.cpp
    normalrs.cpp
    normalsv.cpp
    zufall.cpp
    zufalli.cpp
    zufallrs.cpp
    zufallsv.cpp)
target_folder(grass-sites-perturb-generators "Sites")

add_executable(grass-s-perturb main.cpp)
target_link_libraries(grass-s-perturb PRIVATE grass-sites-perturb-generators grass-site-file grass-gis)
set_target_properties(grass-s-perturb PROPERTIES
    OUTPUT_NAME s.perturb
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-s-perturb "Sites")
