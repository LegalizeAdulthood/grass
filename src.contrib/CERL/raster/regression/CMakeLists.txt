add_library(grass-cerl-regression STATIC regression.cpp)
target_include_directories(grass-cerl-regression PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(grass-cerl-regression PRIVATE grass-gmath)
target_folder(grass-cerl-regression "Contributed")
