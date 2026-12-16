add_subdirectory(m.cogo)

add_library(grass-geocentric-options STATIC geocentric_options.cpp)
target_include_directories(grass-geocentric-options PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(grass-geocentric-options PRIVATE grass-gis)
target_folder(grass-geocentric-options "Miscellaneous")

add_subdirectory(m.ll2gc)
add_subdirectory(m.gc2ll)
add_subdirectory(m.flip)
add_subdirectory(m.kappa)
