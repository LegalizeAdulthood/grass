add_executable(grass-imagery-subgroup main.cpp ask_files.cpp mke_subgrp.cpp)
target_link_libraries(grass-imagery-subgroup PRIVATE grass-imagery grass-vask grass-gis)
set_target_properties(grass-imagery-subgroup PROPERTIES
    OUTPUT_NAME subgroup
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/imagery$<0:>")
target_folder(grass-imagery-subgroup "Imagery/Groups")
