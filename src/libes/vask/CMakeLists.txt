add_library(grass-vask STATIC
    V_acc.cpp
    V_call.cpp
    V_clear.cpp
    V_const.cpp
    V_error.cpp
    V_exit.cpp
    V_init.cpp
    V_line.cpp
    V_ques.cpp
    V_support.cpp
    V_trim_dec.cpp)
target_compile_definitions(grass-vask PRIVATE MAKE_VASK_LIB)
target_include_directories(grass-vask
    PRIVATE "${PROJECT_BINARY_DIR}/include"
    PUBLIC "${PROJECT_SOURCE_DIR}/src/include")
target_link_libraries(grass-vask PRIVATE grass-gis)

find_package(unofficial-pdcurses CONFIG QUIET)
if(TARGET unofficial::pdcurses::pdcurses)
    target_link_libraries(grass-vask PUBLIC unofficial::pdcurses::pdcurses)
    set(CMAKE_REQUIRED_LIBRARIES unofficial::pdcurses::pdcurses)
else()
    set(CURSES_NEED_NCURSES TRUE)
    set(CURSES_NEED_WIDE TRUE)
    find_package(Curses REQUIRED)
    target_include_directories(grass-vask SYSTEM PUBLIC ${CURSES_INCLUDE_DIRS})
    target_compile_options(grass-vask PRIVATE ${CURSES_CFLAGS})
    target_link_libraries(grass-vask PUBLIC ${CURSES_LIBRARIES})
    set(CMAKE_REQUIRED_INCLUDES ${CURSES_INCLUDE_DIRS})
    set(CMAKE_REQUIRED_LIBRARIES ${CURSES_LIBRARIES})
    include(CheckCXXSymbolExists)
    check_cxx_symbol_exists(setenv "stdlib.h" HAVE_CURSES_SETENV)
    if(HAVE_CURSES_SETENV)
        target_compile_definitions(grass-vask PRIVATE HAVE_CURSES_SETENV)
    endif()
endif()

include(CheckCXXSymbolExists)
check_cxx_symbol_exists(keypad "curses.h" HAVE_KEYPAD)
if(HAVE_KEYPAD)
    target_compile_definitions(grass-vask PRIVATE HAVE_KEYPAD)
endif()

target_folder(grass-vask "Libraries")
