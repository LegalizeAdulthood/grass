find_package(OpenGL REQUIRED)
find_package(TIFF REQUIRED)

add_library(grass-ogsf STATIC
    GS2.cpp
    GSX.cpp
    GS_util.cpp
    Gs3.cpp
    gs.cpp
    gsd_wire.cpp
    gsd_surf.cpp
    gsd_views.cpp
    gsd_prim.cpp
    gs_bm.cpp
    gs_norms.cpp
    gs_query.cpp
    gsd_objs.cpp
    gsd_img.cpp
    gsd_img_ppm.cpp
    gsd_img_tif.cpp
    gsd_cplane.cpp
    trans.cpp
    GV2.cpp
    Gv3.cpp
    gv.cpp
    gvd.cpp
    gv_quick.cpp
    gsdrape.cpp
    GP2.cpp
    Gp3.cpp
    gp.cpp
    gpd.cpp
    gsds.cpp
    gsd_legend.cpp
    GK2.cpp
    gsdiff.cpp
    gsget.cpp
    gk.cpp
    gsd_label.cpp
    gsd_fonts.cpp
    gvl.cpp
    GVL2.cpp)
target_include_directories(grass-ogsf PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(grass-ogsf PUBLIC OpenGL::GL OpenGL::GLU
    PRIVATE grass-gis grass-bitmap grass-linkm grass-vect32 grass-image TIFF::TIFF)
target_folder(grass-ogsf "Libraries")
