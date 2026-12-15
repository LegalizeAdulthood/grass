add_executable(grass-g-findfile main.cpp)
target_include_directories(grass-g-findfile PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../../private")
target_link_libraries(grass-g-findfile PRIVATE grass-gis)
set_target_properties(grass-g-findfile PROPERTIES
    OUTPUT_NAME g.findfile
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-g-findfile "General")
