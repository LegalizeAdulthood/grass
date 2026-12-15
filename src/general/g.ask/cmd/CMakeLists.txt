add_executable(grass-g-ask main.cpp)
target_include_directories(grass-g-ask PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../../private")
target_link_libraries(grass-g-ask PRIVATE grass-gis)
set_target_properties(grass-g-ask PROPERTIES
    OUTPUT_NAME g.ask
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-g-ask "General")
