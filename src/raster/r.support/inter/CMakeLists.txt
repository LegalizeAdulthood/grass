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

install(TARGETS grass-modcats RUNTIME DESTINATION etc COMPONENT vector-core)

include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")

add_executable(grass-r-support-inter support.cpp hitreturn.cpp)
target_process_features(grass-r-support-inter)
set(command_directory cmd)
if(CMAKE_CONFIGURATION_TYPES)
    string(APPEND command_directory "/$<CONFIG>")
endif()
target_compile_definitions(grass-r-support-inter PRIVATE
    GRASS_COMMAND_DIRECTORY="${command_directory}")
target_link_libraries(grass-r-support-inter PRIVATE grass-r-support-histogram)
add_dependencies(grass-r-support-inter
    grass-modhead grass-modcats grass-modhist grass-modcolr grass-r-null)
set_target_properties(grass-r-support-inter PROPERTIES
    OUTPUT_NAME r.support
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-r-support-inter "Raster/Interactive")
