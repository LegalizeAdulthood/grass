add_executable(grass-g-filename main.cpp)
target_include_directories(grass-g-filename PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../../private")
target_link_libraries(grass-g-filename PRIVATE grass-gis)
set_target_properties(grass-g-filename PROPERTIES
    OUTPUT_NAME g.filename
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-g-filename "General")
