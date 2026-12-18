add_library(grass-linkm STATIC
    init.cpp
    new.cpp
    next.cpp
    oom.cpp
    dispose.cpp)
target_include_directories(grass-linkm
    PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/private"
    PUBLIC "${PROJECT_SOURCE_DIR}/src/include")
target_folder(grass-linkm "Libraries")

install(TARGETS grass-linkm ARCHIVE DESTINATION lib COMPONENT vector-core)
install(FILES "${PROJECT_SOURCE_DIR}/src/include/linkm.h"
    DESTINATION include COMPONENT vector-core)
