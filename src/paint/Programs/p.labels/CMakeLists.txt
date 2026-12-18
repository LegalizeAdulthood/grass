add_executable(grass-p-labels
    main.cpp modify.cpp output.cpp gather.cpp proc_new.cpp proc_old.cpp setup.cpp update.cpp)
target_link_libraries(grass-p-labels PRIVATE grass-vask grass-gis)
set_target_properties(grass-p-labels PROPERTIES
    OUTPUT_NAME p.labels
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-p-labels "Paint")

grass_install_interactive(print-tools grass-p-labels)
grass_install_frontends(print-tools p.labels)
