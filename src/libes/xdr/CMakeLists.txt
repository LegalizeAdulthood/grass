add_library(grass-xdr STATIC xdr.cpp)
target_include_directories(grass-xdr PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_folder(grass-xdr "Libraries")
