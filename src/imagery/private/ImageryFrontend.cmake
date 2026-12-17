include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")

function(target_imagery_frontend target command)
    set(command_directory cmd)
    if(CMAKE_CONFIGURATION_TYPES)
        string(APPEND command_directory "/$<CONFIG>")
    endif()
    target_compile_definitions("${target}" PRIVATE
        GRASS_IMAGERY_COMMAND_DIRECTORY="${command_directory}")
    target_include_directories("${target}" PRIVATE "${CMAKE_CURRENT_FUNCTION_LIST_DIR}")
    target_process_features("${target}")
    target_link_libraries("${target}" PRIVATE grass-imagery grass-gis)
    add_dependencies("${target}" "${command}")
    set_target_properties("${target}" PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
    target_folder("${target}" "Imagery/Interactive")
endfunction()
