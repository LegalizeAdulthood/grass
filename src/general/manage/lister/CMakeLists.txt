add_executable(grass-lister-cell cell.cpp)
add_executable(grass-lister-dig dig.cpp)
add_executable(grass-lister-site-lists site_lists.cpp)

foreach(target IN ITEMS grass-lister-cell grass-lister-dig grass-lister-site-lists)
    target_link_libraries(${target} PRIVATE grass-gis)
    set_target_properties(${target} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/lister$<0:>")
    target_folder(${target} "General/Listers")
endforeach()

set_target_properties(grass-lister-cell PROPERTIES OUTPUT_NAME cell)
set_target_properties(grass-lister-dig PROPERTIES OUTPUT_NAME dig)
set_target_properties(grass-lister-site-lists PROPERTIES OUTPUT_NAME site_lists)
