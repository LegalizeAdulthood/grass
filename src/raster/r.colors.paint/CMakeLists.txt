if(TARGET grass-paint-applib)
    include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")

    add_executable(grass-r-colors-paint main.cpp readfile.cpp range.cpp assign_color.cpp)
    set(command_directory cmd)
    if(CMAKE_CONFIGURATION_TYPES)
        string(APPEND command_directory "/$<CONFIG>")
    endif()
    target_compile_definitions(grass-r-colors-paint PRIVATE
        GRASS_COMMAND_DIRECTORY="${command_directory}")
    target_process_features(grass-r-colors-paint)
    target_link_libraries(grass-r-colors-paint PRIVATE grass-paint-applib grass-gis)
    add_dependencies(grass-r-colors-paint grass-r-rescale)
    set_target_properties(grass-r-colors-paint PROPERTIES
        OUTPUT_NAME r.colors.paint
        RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
    target_folder(grass-r-colors-paint "Raster")
    file(COPY Gcolortab DESTINATION "${PROJECT_BINARY_DIR}/etc")
    install(DIRECTORY Gcolortab DESTINATION etc COMPONENT raster-tools)
endif()
