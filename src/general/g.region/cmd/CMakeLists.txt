add_executable(grass-g-region adjust.cpp main.cpp printwindow.cpp zoom.cpp)
target_include_directories(grass-g-region PRIVATE "${PROJECT_BINARY_DIR}/include")
target_link_libraries(grass-g-region PRIVATE grass-vect32 grass-proj grass-gis)
set_target_properties(grass-g-region PROPERTIES
    OUTPUT_NAME g.region
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-g-region "General")

install(TARGETS grass-g-region RUNTIME DESTINATION cmd COMPONENT projection-core)