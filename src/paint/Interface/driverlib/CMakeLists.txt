include(CheckIncludeFileCXX)
check_include_file_cxx(termios.h HAVE_PAINT_TERMIOS_H)

if(HAVE_PAINT_TERMIOS_H)
    add_library(grass-paint-driver STATIC interface.cpp io.cpp colors.cpp)
    target_compile_definitions(grass-paint-driver PUBLIC PAINT_DRIVERLIB
        PRIVATE HAVE_TERMIOS_H)
    target_include_directories(grass-paint-driver PRIVATE "${PROJECT_BINARY_DIR}/include"
        "${CMAKE_CURRENT_SOURCE_DIR}/..")
    target_link_libraries(grass-paint-driver PUBLIC grass-lock)
    target_folder(grass-paint-driver "Paint")
endif()
