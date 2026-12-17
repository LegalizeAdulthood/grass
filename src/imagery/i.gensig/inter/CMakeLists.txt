include("${PROJECT_SOURCE_DIR}/src/imagery/private/ImageryFrontend.cmake")
add_executable(grass-i-gensig-inter main.cpp)
set_target_properties(grass-i-gensig-inter PROPERTIES OUTPUT_NAME i.gensig)
target_imagery_frontend(grass-i-gensig-inter grass-i-gensig)
