add_executable(grass-g-remove init.cpp remove.cpp)
target_link_libraries(grass-g-remove PRIVATE grass-manage grass-gis)
set_target_properties(grass-g-remove PROPERTIES
    OUTPUT_NAME g.remove
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-g-remove "General")

include(CheckCXXSymbolExists)
check_cxx_symbol_exists(execv "unistd.h" HAVE_EXECV)
check_cxx_symbol_exists(_spawnv "process.h" HAVE_SPAWNV)

add_executable(grass-g-list init.cpp list.cpp)
target_include_directories(grass-g-list PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../../private")
target_link_libraries(grass-g-list PRIVATE grass-manage grass-gis)
target_compile_definitions(grass-g-list PRIVATE
    GRASS_EXECUTABLE_SUFFIX="${CMAKE_EXECUTABLE_SUFFIX}"
    $<$<BOOL:${HAVE_EXECV}>:HAVE_EXECV>
    $<$<BOOL:${HAVE_SPAWNV}>:HAVE_SPAWNV>)
set_target_properties(grass-g-list PROPERTIES
    OUTPUT_NAME g.list
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-g-list "General")
add_dependencies(grass-g-list grass-lister-cell grass-lister-dig grass-lister-site-lists)

add_executable(grass-g-copy init.cpp copy.cpp)
target_link_libraries(grass-g-copy PRIVATE grass-manage grass-gis)
set_target_properties(grass-g-copy PROPERTIES
    OUTPUT_NAME g.copy
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-g-copy "General")

add_executable(grass-g-rename init.cpp rename.cpp)
target_link_libraries(grass-g-rename PRIVATE grass-manage grass-gis)
set_target_properties(grass-g-rename PROPERTIES
    OUTPUT_NAME g.rename
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-g-rename "General")

grass_install_commands(raster-inference grass-g-remove)
