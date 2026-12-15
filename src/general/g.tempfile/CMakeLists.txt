add_executable(grass-g-tempfile main.cpp)
target_include_directories(grass-g-tempfile PRIVATE "${PROJECT_BINARY_DIR}/include")
target_link_libraries(grass-g-tempfile PRIVATE grass-gis)
set_target_properties(grass-g-tempfile PROPERTIES
    OUTPUT_NAME g.tempfile
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-g-tempfile "General")
