include(FetchContent)
FetchContent_Declare(grass_togl
    URL https://codeload.github.com/NGSolve/netgen/tar.gz/refs/tags/v6.2.2307
    URL_HASH SHA256=e62a9cca2e727797dddadf04de308594f46863f2cac47adb5f51bd8b8c7884aa
    SOURCE_SUBDIR grass-no-cmake)
FetchContent_MakeAvailable(grass_togl)
set(togl_source "${grass_togl_SOURCE_DIR}/ng/Togl2.1")

set(GRASS_TCL_SOURCE_DIR "$ENV{GRASS_TCL_SOURCE_DIR}" CACHE PATH "Matching Tcl source tree")
set(GRASS_TK_SOURCE_DIR "$ENV{GRASS_TK_SOURCE_DIR}" CACHE PATH "Matching Tk source tree")
find_path(togl_tcl_private tclInt.h HINTS "${GRASS_TCL_SOURCE_DIR}/generic"
    "${TCL_INCLUDE_PATH}/tcl-private/generic" "${TCL_INCLUDE_PATH}/../PrivateHeaders")
find_path(togl_tk_private tkInt.h HINTS "${GRASS_TK_SOURCE_DIR}/generic"
    "${TK_INCLUDE_PATH}/tk-private/generic" "${TK_INCLUDE_PATH}/../PrivateHeaders")

# The Cocoa SDK may contain just public headers. Use the matching
# sources when its installed headers do not expose the private Tk API.
if(GRASS_HAVE_NVIZ_COCOA AND (NOT togl_tcl_private OR NOT togl_tk_private))
    file(STRINGS "${TCL_INCLUDE_PATH}/tcl.h" tcl_patch REGEX "^#define TCL_PATCH_LEVEL")
    file(STRINGS "${TK_INCLUDE_PATH}/tk.h" tk_patch REGEX "^#define TK_PATCH_LEVEL")
    if(NOT tcl_patch MATCHES "8[.]6[.]18" OR NOT tk_patch MATCHES "8[.]6[.]18")
        message(FATAL_ERROR "Set GRASS_TCL_SOURCE_DIR and GRASS_TK_SOURCE_DIR to match the Tcl/Tk SDK")
    endif()
    FetchContent_Declare(grass_tcl_private
        URL https://codeload.github.com/tcltk/tcl/tar.gz/refs/tags/core-8-6-18
        URL_HASH SHA256=b4461184488d1bbd218f78c1f96f19c08d02d790b29d6051543c5a4632b74335
        SOURCE_SUBDIR grass-no-cmake)
    FetchContent_Declare(grass_tk_private
        URL https://codeload.github.com/tcltk/tk/tar.gz/refs/tags/core-8-6-18
        URL_HASH SHA256=8c1d775126c39124c89752737c32c23636b3cd308d0445977aec58cfbc42c46c
        SOURCE_SUBDIR grass-no-cmake)
    FetchContent_MakeAvailable(grass_tcl_private grass_tk_private)
    set(togl_tcl_private "${grass_tcl_private_SOURCE_DIR}/generic")
    set(togl_tk_private "${grass_tk_private_SOURCE_DIR}/generic")
endif()
if(NOT togl_tcl_private OR NOT togl_tk_private)
    message(FATAL_ERROR "NVIZ requires Tcl and Tk 8.6 private development headers for Togl")
endif()

set(togl_kind STATIC)
set(togl_backend TOGL_X11)
set(togl_platform unix)
if(GRASS_HAVE_NVIZ_WGL)
    set(togl_kind SHARED)
    set(togl_backend TOGL_WGL)
    set(togl_platform win)
elseif(GRASS_HAVE_NVIZ_COCOA)
    enable_language(OBJC)
    set(togl_backend TOGL_NSOPENGL)
    set_source_files_properties("${togl_source}/togl.c" PROPERTIES LANGUAGE OBJC)
endif()

add_library(grass-togl ${togl_kind}
    "${togl_source}/togl.c" "${togl_source}/toglProcAddr.c"
    "${togl_source}/toglStubInit.c")
target_include_directories(grass-togl SYSTEM PUBLIC "${togl_source}" PRIVATE
    "${togl_tcl_private}" "${togl_tcl_private}/../${togl_platform}"
    "${togl_tk_private}" "${togl_tk_private}/../${togl_platform}"
    "${togl_tk_private}/ttk")
target_compile_definitions(grass-togl PUBLIC ${togl_backend} PRIVATE BUILD_togl=1
    STDC_HEADERS=1 TOGL_USE_FONTS=0)
target_link_libraries(grass-togl PUBLIC grass-nviz-tcltk OpenGL::GL OpenGL::GLU)
target_folder(grass-togl "Contributed/NVIZ")
if(GRASS_HAVE_NVIZ_WGL)
    target_compile_definitions(grass-togl PRIVATE UNICODE _UNICODE)
    target_link_libraries(grass-togl PRIVATE gdi32 user32)
elseif(GRASS_HAVE_NVIZ_COCOA)
    find_library(COCOA_FRAMEWORK Cocoa REQUIRED)
    target_include_directories(grass-togl SYSTEM PRIVATE "${togl_tk_private}/../macosx")
    target_link_libraries(grass-togl PRIVATE "${COCOA_FRAMEWORK}")
else()
    find_package(X11 REQUIRED COMPONENTS Xmu)
    target_link_libraries(grass-togl PRIVATE X11::Xmu)
endif()

add_executable(grass-nviz
    nvizMain.cpp nvizAppInit.cpp nviz_init.cpp init_commands.cpp
    change_view.cpp draw.cpp exag.cpp glwrappers.cpp lights.cpp map_obj.cpp
    misc.cpp position.cpp quick_draw.cpp anim_support.cpp cutplane_obj.cpp
    script_support.cpp do_zoom.cpp label.cpp togl_cb.cpp bitmap_font.cpp)
target_compile_definitions(grass-nviz PRIVATE USE_NON_CONST USE_INTERP_RESULT)
if(GRASS_HAVE_NVIZ_GLX)
    target_compile_definitions(grass-nviz PRIVATE GRASS_HAVE_NVIZ_GLX)
endif()
target_include_directories(grass-nviz PRIVATE "${PROJECT_BINARY_DIR}/include")
target_link_libraries(grass-nviz PRIVATE grass-togl grass-ogsf grass-gis
    grass-bitmap grass-stroke-font-reader)
set_target_properties(grass-nviz PROPERTIES OUTPUT_NAME nviz)
target_folder(grass-nviz "Contributed/NVIZ")

grass_install_runtime(bin nviz grass-nviz)
if(GRASS_HAVE_NVIZ_WGL)
    grass_install_runtime(bin nviz grass-togl)
    get_filename_component(tcl_libdir "${TCL_LIBRARY}" DIRECTORY)
    get_filename_component(tk_libdir "${TK_LIBRARY}" DIRECTORY)
    find_file(nviz_tcl_runtime NAMES tcl86t.dll tcl86.dll HINTS "${tcl_libdir}/../bin" REQUIRED)
    find_file(nviz_tk_runtime NAMES tk86t.dll tk86.dll HINTS "${tk_libdir}/../bin" REQUIRED)
    find_path(nviz_tcl_scripts init.tcl HINTS "${tcl_libdir}/tcl8.6" REQUIRED)
    find_path(nviz_tk_scripts tk.tcl HINTS "${tk_libdir}/tk8.6" REQUIRED)
    install(FILES "${nviz_tcl_runtime}" "${nviz_tk_runtime}" DESTINATION bin COMPONENT nviz)
    install(DIRECTORY "${nviz_tcl_scripts}/" DESTINATION etc/nviz2.2/tcl8.6 COMPONENT nviz)
    install(DIRECTORY "${nviz_tk_scripts}/" DESTINATION etc/nviz2.2/tk8.6 COMPONENT nviz)
endif()

set(nviz_root "${CMAKE_CURRENT_SOURCE_DIR}/..")
install(DIRECTORY "${nviz_root}/scripts/" DESTINATION etc/nviz2.2/scripts COMPONENT nviz
    FILES_MATCHING PATTERN "*.tcl" PATTERN "*Index" PATTERN "nviz2.2_script"
    PATTERN "script_get_line" PATTERN "script_play" PATTERN "script_tools"
    PATTERN "script_file_tools")
install(DIRECTORY "${nviz_root}/bitmaps/" DESTINATION etc/nviz2.2/bitmaps COMPONENT nviz)
install(FILES "${togl_source}/LICENSE" DESTINATION etc/nviz2.2
    RENAME Togl-LICENSE COMPONENT nviz)
