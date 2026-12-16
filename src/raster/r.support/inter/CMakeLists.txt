add_executable(grass-modhead
    modhead.cpp ask_format.cpp hitreturn.cpp row_addr.cpp
    check_un.cpp check_new.cpp check_old.cpp factors.cpp)
target_include_directories(grass-modhead PRIVATE
    "${PROJECT_BINARY_DIR}/include"
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private")
target_link_libraries(grass-modhead PRIVATE grass-gis grass-edit grass-vask)

add_executable(grass-modcats modcats.cpp)
target_link_libraries(grass-modcats PRIVATE grass-gis grass-edit)

add_executable(grass-modhist modhist.cpp)
target_link_libraries(grass-modhist PRIVATE grass-gis grass-edit)

add_executable(grass-modcolr modcolr.cpp)
target_link_libraries(grass-modcolr PRIVATE grass-gis)

foreach(helper IN ITEMS modhead modcats modhist modcolr)
    set_target_properties(grass-${helper} PROPERTIES
        OUTPUT_NAME "${helper}"
        RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc$<0:>")
    target_folder(grass-${helper} "Raster/Interactive")
endforeach()
