add_executable(grass-r-describe main.cpp describe.cpp dumplist.cpp)
target_link_libraries(grass-r-describe PRIVATE grass-gis)
set_target_properties(grass-r-describe PROPERTIES
    OUTPUT_NAME r.describe
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-describe "Raster")
