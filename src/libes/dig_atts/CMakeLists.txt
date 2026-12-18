add_library(grass-dig-atts STATIC
    atts_init.cpp
    read_att.cpp
    write_att.cpp)
target_include_directories(grass-dig-atts PUBLIC
    "${PROJECT_SOURCE_DIR}/src/include")
target_link_libraries(grass-dig-atts PRIVATE grass-gis)
target_folder(grass-dig-atts "Libraries")

install(TARGETS grass-dig-atts ARCHIVE DESTINATION lib COMPONENT vector-core)
install(FILES "${PROJECT_SOURCE_DIR}/src/include/dig_atts.h"
    DESTINATION include COMPONENT vector-core)
