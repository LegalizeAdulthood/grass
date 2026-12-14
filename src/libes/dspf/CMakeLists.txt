add_library(grass-dspf STATIC
    struct_copy.cpp
    print_info.cpp
    cube_io.cpp
    dspf_header.cpp)
target_include_directories(grass-dspf PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_folder(grass-dspf "Libraries")
