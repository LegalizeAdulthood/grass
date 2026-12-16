add_executable(grass-r-random-surface
    main.cpp calcsd.cpp calcsurf.cpp cpfilter.cpp dd.cpp decay.cpp digits.cpp
    gasdev.cpp gennorm.cpp init.cpp makebigf.cpp makepp.cpp random.cpp save.cpp
    zero.cpp)
target_link_libraries(grass-r-random-surface PRIVATE grass-gis)
set_target_properties(grass-r-random-surface PROPERTIES
    OUTPUT_NAME r.random.surface
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-random-surface "Raster")
