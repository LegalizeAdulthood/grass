add_library(grass-r-reclass-inter-common STATIC
    do_reclass.cpp dots.cpp maketable.cpp)
target_link_libraries(grass-r-reclass-inter-common
    PUBLIC grass-r-reclass-rules
    PRIVATE grass-vask)
target_folder(grass-r-reclass-inter-common "Raster/Interactive")

add_executable(grass-r-reclass-inter reclass.cpp set_cats.cpp)
target_link_libraries(grass-r-reclass-inter PRIVATE
    grass-r-reclass-inter-common grass-edit)
add_executable(grass-r-mask-inter mask.cpp maskinfo.cpp makemask.cpp)
target_link_libraries(grass-r-mask-inter PRIVATE
    grass-r-reclass-inter-common grass-manage)

foreach(command IN ITEMS reclass mask)
    set_target_properties(grass-r-${command}-inter PROPERTIES
        OUTPUT_NAME r.${command}
        RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
    target_folder(grass-r-${command}-inter "Raster/Interactive")
endforeach()
