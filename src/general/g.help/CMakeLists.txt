add_executable(grass-g-help main.cpp menu.cpp do_leave.cpp)
target_link_libraries(grass-g-help PRIVATE grass-gis grass-vask)
set_target_properties(grass-g-help PROPERTIES
    OUTPUT_NAME g.help
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-g-help "General/Interactive")

file(COPY help DESTINATION "${PROJECT_BINARY_DIR}/etc")

install(DIRECTORY help DESTINATION etc COMPONENT help)
