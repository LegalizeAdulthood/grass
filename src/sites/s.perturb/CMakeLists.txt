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
