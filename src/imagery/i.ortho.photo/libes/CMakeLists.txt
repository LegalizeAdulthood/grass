add_library(grass-ortho-matrix STATIC
    error.cpp isnull.cpp m_add.cpp m_copy.cpp m_inverse.cpp m_mult.cpp
    m_transpose.cpp m_zero.cpp)
target_include_directories(grass-ortho-matrix PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_folder(grass-ortho-matrix "Imagery")

add_library(grass-orthophoto-files STATIC
    ask_camera.cpp cam.cpp cam_info.cpp camera.cpp find_camera.cpp
    fopen_camera.cpp ls_cameras.cpp open_camera.cpp title_camera.cpp
    elev.cpp group_elev.cpp ls_elev.cpp init.cpp init_info.cpp find_init.cpp
    ref_points.cpp conz_points.cpp)
target_link_libraries(grass-orthophoto-files PRIVATE grass-imagery grass-gis)
target_include_directories(grass-orthophoto-files PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_folder(grass-orthophoto-files "Imagery")

add_library(grass-orthophoto-transform STATIC georef.cpp orthoref.cpp)
target_link_libraries(grass-orthophoto-transform PRIVATE grass-ortho-matrix grass-imagery grass-gis)
target_include_directories(grass-orthophoto-transform PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_folder(grass-orthophoto-transform "Imagery")

add_library(grass-orthophoto-raster STATIC ortho_raster.cpp)
target_link_libraries(grass-orthophoto-raster PUBLIC grass-imagery-rectify
                      PRIVATE grass-orthophoto-transform grass-imagery grass-gis)
target_include_directories(grass-orthophoto-raster PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_folder(grass-orthophoto-raster "Imagery")
