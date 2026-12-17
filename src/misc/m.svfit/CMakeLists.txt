add_executable(grass-m-svfit
    main.cpp premodel.cpp cdpath.cpp dparam.cpp updparam.cpp solve.cpp hgnio.cpp
    save.cpp pltmodl.cpp pltline.cpp pltsph.cpp pltexp.cpp pltgaus.cpp pltquad.cpp plthole.cpp)
target_link_libraries(grass-m-svfit PRIVATE grass-gmath grass-gis)
target_include_directories(grass-m-svfit PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-m-svfit PROPERTIES
    OUTPUT_NAME m.svfit
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-m-svfit "Miscellaneous")
