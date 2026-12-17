include("${PROJECT_SOURCE_DIR}/src/imagery/private/ImageryFrontend.cmake")
add_executable(grass-i-gensigset-inter main.cpp)
set_target_properties(grass-i-gensigset-inter PROPERTIES OUTPUT_NAME i.gensigset)
target_imagery_frontend(grass-i-gensigset-inter grass-i-gensigset)
