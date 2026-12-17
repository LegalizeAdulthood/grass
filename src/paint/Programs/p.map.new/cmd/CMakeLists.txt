if(TARGET grass-paint-applib)
    add_library(grass-p-map-new-parser OBJECT
        case.cpp cellfile.cpp chk_scale.cpp comment.cpp error.cpp input.cpp input_pat.cpp
        key_data.cpp label.cpp lblfile.cpp outline.cpp parse_list.cpp plfile.cpp scan_gis.cpp
        scan_misc.cpp scan_ref.cpp session.cpp sitefile.cpp title.cpp vectfile.cpp
        vectr_info.cpp windfile.cpp yesno.cpp regionfile.cpp linefile.cpp
        getrast.cpp getvect.cpp getsite.cpp getdata.cpp getd.cpp getpat.cpp)
    target_link_libraries(grass-p-map-new-parser PRIVATE
        grass-paint-applib grass-vect32 grass-gis grass-icon)
    target_include_directories(grass-p-map-new-parser PRIVATE "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
    target_folder(grass-p-map-new-parser "Paint")
endif()
