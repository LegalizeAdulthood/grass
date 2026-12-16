include(CheckCXXSymbolExists)
check_cxx_symbol_exists(execv "unistd.h" HAVE_EXECV)
check_cxx_symbol_exists(_spawnvp "process.h" HAVE_SPAWNVP)
check_cxx_symbol_exists(setenv "stdlib.h" HAVE_SETENV)
check_cxx_symbol_exists(_putenv_s "stdlib.h" HAVE_PUTENV_S)

add_executable(grass-g-parser main.cpp)
target_include_directories(grass-g-parser PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../private")
target_compile_definitions(grass-g-parser PRIVATE
    $<$<BOOL:${HAVE_EXECV}>:HAVE_EXECV>
    $<$<BOOL:${HAVE_SPAWNVP}>:HAVE_SPAWNVP>
    $<$<BOOL:${HAVE_SETENV}>:HAVE_SETENV>
    $<$<BOOL:${HAVE_PUTENV_S}>:HAVE_PUTENV_S>)
target_link_libraries(grass-g-parser PRIVATE grass-gis)
set_target_properties(grass-g-parser PROPERTIES
    OUTPUT_NAME g.parser
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-g-parser "General")
