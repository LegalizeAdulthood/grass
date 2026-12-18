find_package(BISON 3.0 REQUIRED)
find_package(FLEX REQUIRED)

bison_target(BinferParser binfer.y
    "${CMAKE_CURRENT_BINARY_DIR}/y.tab.cpp"
    DEFINES_FILE "${CMAKE_CURRENT_BINARY_DIR}/y.tab.h")
# Flex expects UNIX line endings in its specification.
file(GENERATE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/binfer.l"
    INPUT "${CMAKE_CURRENT_SOURCE_DIR}/binfer.l" NEWLINE_STYLE UNIX)
flex_target(BinferScanner "${CMAKE_CURRENT_BINARY_DIR}/binfer.l"
    "${CMAKE_CURRENT_BINARY_DIR}/lex.yy.cpp")
add_flex_bison_dependency(BinferScanner BinferParser)

add_executable(grass-r-binfer
    ${BISON_BinferParser_OUTPUTS}
    ${FLEX_BinferScanner_OUTPUTS}
    symtab.cpp
    table.cpp
    main.cpp
    flags.cpp
    engine.cpp
    misc.cpp
    reclass.cpp
    yywrap.cpp)
target_include_directories(grass-r-binfer PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}" "${CMAKE_CURRENT_BINARY_DIR}"
    "${PROJECT_BINARY_DIR}/include")
target_link_libraries(grass-r-binfer PRIVATE grass-gis)
set_target_properties(grass-r-binfer PROPERTIES
    OUTPUT_NAME r.binfer
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-binfer "Raster")

include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")
target_process_features(grass-r-binfer)

grass_install_commands(raster-inference grass-r-binfer)
