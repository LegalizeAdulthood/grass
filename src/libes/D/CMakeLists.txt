add_library(grass-d STATIC
    Dcell.cpp
    Dchoose.cpp
    Dclear.cpp
    Derase.cpp
    Dnew.cpp
    Dremove.cpp
    Dscreen.cpp)
target_include_directories(grass-d PUBLIC "${PROJECT_SOURCE_DIR}/src/include")
target_link_libraries(grass-d PRIVATE grass-display grass-raster grass-gis)
target_folder(grass-d "Libraries")

if(USE_G_SOCKS OR GRASS_USE_MONITOR_FIFO OR USE_MONITOR_NAMED_PIPES)
    install(TARGETS grass-d ARCHIVE DESTINATION lib COMPONENT monitor-client)
    install(FILES "${PROJECT_SOURCE_DIR}/src/include/D.h"
        DESTINATION include COMPONENT monitor-client)
endif()
