include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")

function(target_vector_interchange target)
    target_process_features("${target}")
    target_include_directories("${target}" PRIVATE "${CMAKE_CURRENT_FUNCTION_LIST_DIR}")
    target_link_libraries("${target}" PRIVATE grass-gis)
    if(CMAKE_CONFIGURATION_TYPES)
        target_compile_definitions("${target}" PRIVATE
            GRASS_COMMAND_BUILD_DIRECTORY="cmd/$<CONFIG>")
    else()
        target_compile_definitions("${target}" PRIVATE
            GRASS_COMMAND_BUILD_DIRECTORY="cmd")
    endif()
endfunction()

function(add_vector_interchange target name source)
    add_executable("${target}" "${source}")
    target_vector_interchange("${target}")
    set_target_properties("${target}" PROPERTIES
        OUTPUT_NAME "${name}"
        RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
    target_folder("${target}" "Vector")
endfunction()
