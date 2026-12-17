add_executable(grass-sroff main.cpp block.cpp center.cpp column.cpp divider.cpp eject.cpp output.cpp parse.cpp text.cpp title.cpp top_page.cpp xalloc.cpp)
set_target_properties(grass-sroff PROPERTIES
    OUTPUT_NAME sroff
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc$<0:>")
target_folder(grass-sroff "Sites")
