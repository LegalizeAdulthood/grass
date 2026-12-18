find_package(OpenGL REQUIRED)
if(NOT TARGET OpenGL::GLU)
    message(FATAL_ERROR "NVIZ requires GLU in addition to OpenGL")
endif()
find_package(TCL REQUIRED)
if(NOT TCLTK_FOUND)
    message(FATAL_ERROR "NVIZ requires both Tcl and Tk development libraries")
endif()

include(CMakePushCheckState)
include(CheckCSourceCompiles)
cmake_push_check_state(RESET)
set(CMAKE_REQUIRED_INCLUDES "${TCL_INCLUDE_PATH}" "${TK_INCLUDE_PATH}")
set(CMAKE_REQUIRED_LIBRARIES OpenGL::GL)
check_c_source_compiles([=[
    #include <windows.h>
    #include <GL/gl.h>
    int main(void) { return wglGetCurrentContext() != 0; }
]=] GRASS_HAVE_NVIZ_WGL)
set(CMAKE_REQUIRED_LIBRARIES OpenGL::GL "${TK_LIBRARY}" "${TCL_LIBRARY}")
check_c_source_compiles([=[
    #define MAC_OSX_TK 1
    #include <OpenGL/OpenGL.h>
    #include <tkMacOSX.h>
    int main(void) { Tk_MacOSXSetupTkNotifier(); return CGLGetCurrentContext() != 0; }
]=] GRASS_HAVE_NVIZ_COCOA)
if(NOT GRASS_HAVE_NVIZ_WGL AND NOT GRASS_HAVE_NVIZ_COCOA)
    find_package(X11 REQUIRED)
    list(APPEND CMAKE_REQUIRED_INCLUDES "${OPENGL_INCLUDE_DIR}" "${X11_INCLUDE_DIR}")
    list(APPEND CMAKE_REQUIRED_LIBRARIES X11::X11)
    check_c_source_compiles([=[
        #include <GL/glx.h>
        int main(void) { return glXGetCurrentContext() != 0; }
    ]=] GRASS_HAVE_NVIZ_GLX)
    if(NOT GRASS_HAVE_NVIZ_GLX)
        message(FATAL_ERROR "NVIZ requires WGL, Cocoa OpenGL, or GLX")
    endif()
endif()

set(CMAKE_REQUIRED_LIBRARIES "${TK_LIBRARY}" "${TCL_LIBRARY}")
check_c_source_compiles([=[
    #include <tcl.h>
    #include <tk.h>
    #if TCL_MAJOR_VERSION != 8 || TCL_MINOR_VERSION != 6
    #error NVIZ needs Tcl 8.6
    #endif
    #if TK_MAJOR_VERSION != TCL_MAJOR_VERSION || TK_MINOR_VERSION != TCL_MINOR_VERSION
    #error NVIZ needs a matching Tk SDK
    #endif
    int main(void)
    {
        Tcl_Interp *interp = Tcl_CreateInterp();
        int result = Tk_Init(interp);
        Tcl_DeleteInterp(interp);
        return result;
    }
]=] GRASS_HAVE_NVIZ_TCLTK)
if(NOT GRASS_HAVE_NVIZ_TCLTK)
    message(FATAL_ERROR "Select matching Tcl and Tk 8.6 headers and libraries for NVIZ")
endif()
cmake_pop_check_state()

add_library(grass-nviz-tcltk INTERFACE)
target_include_directories(grass-nviz-tcltk INTERFACE "${TCL_INCLUDE_PATH}" "${TK_INCLUDE_PATH}")
target_link_libraries(grass-nviz-tcltk INTERFACE "${TK_LIBRARY}" "${TCL_LIBRARY}")
if(GRASS_HAVE_NVIZ_GLX)
    target_link_libraries(grass-nviz-tcltk INTERFACE X11::X11)
endif()

add_subdirectory(src)
