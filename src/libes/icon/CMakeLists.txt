add_library(grass-icon STATIC
    ask_any.cpp ask_new.cpp ask_old.cpp get.cpp get_def.cpp put.cpp
    read.cpp release.cpp scale.cpp write.cpp)
target_link_libraries(grass-icon PUBLIC grass-gis)
target_folder(grass-icon "Libraries")
