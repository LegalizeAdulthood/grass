add_library(grass-gmath STATIC dalloc.cpp)
target_include_directories(grass-gmath
    PUBLIC "${PROJECT_SOURCE_DIR}/src/include")
target_link_libraries(grass-gmath PRIVATE grass-gis)
target_folder(grass-gmath "Libraries")
