include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")
configure_file(v.sdts.meta "${PROJECT_BINARY_DIR}/etc/sdts/v.sdts.meta.tcl" COPYONLY)

add_executable(grass-v-sdts-meta main.cpp)
target_link_libraries(grass-v-sdts-meta PRIVATE grass-gis)
target_process_features(grass-v-sdts-meta)
add_dependencies(grass-v-sdts-meta grass-v-sdts-meta-cp grass-v-sdts-dq-cp)
set_target_properties(grass-v-sdts-meta PROPERTIES
    OUTPUT_NAME v.sdts.meta
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-v-sdts-meta "Contributed")

grass_install_interactive(contributed-sdts grass-v-sdts-meta)
grass_install_frontends(contributed-sdts v.sdts.meta)
install(FILES "${PROJECT_BINARY_DIR}/etc/sdts/v.sdts.meta.tcl"
    DESTINATION etc/sdts COMPONENT contributed-sdts)
