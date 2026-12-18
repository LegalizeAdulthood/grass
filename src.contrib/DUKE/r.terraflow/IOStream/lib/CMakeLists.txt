add_library(grass-terraflow-iostream STATIC
    ami_stream.cc mm.cc mm_utils.cc rtimer.cc)
target_include_directories(grass-terraflow-iostream PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/../include")
target_compile_definitions(grass-terraflow-iostream PRIVATE _FILE_OFFSET_BITS=64)
target_folder(grass-terraflow-iostream "Libraries")
