add_library(grass-display-profile-data STATIC DumpProfile.cpp ExtractProf.cpp InitProfile.cpp utils.cpp)
target_link_libraries(grass-display-profile-data PRIVATE grass-gis)
target_folder(grass-display-profile-data "Display")
