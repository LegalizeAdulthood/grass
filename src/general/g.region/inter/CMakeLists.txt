add_executable(grass-g-region-inter
    main.cpp
    cur_frm_db.cpp
    cur_frm_df.cpp
    cur_to_db.cpp
    edit.cpp
    from_cell.cpp
    from_sites.cpp
    from_vect.cpp
    from_view.cpp
    lister.cpp
    mke_curr.cpp
    modify_cur.cpp
    modify_db.cpp
    new_db.cpp
    set.cpp
    yes.cpp)
target_include_directories(grass-g-region-inter PRIVATE
    "${PROJECT_BINARY_DIR}/include"
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private")
target_link_libraries(grass-g-region-inter PRIVATE
    grass-edit grass-vect32 grass-gis)
set_target_properties(grass-g-region-inter PROPERTIES
    OUTPUT_NAME g.region
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-g-region-inter "General/Interactive")
