add_executable(grass-get-mod-time getModTime.cpp)
set_target_properties(grass-get-mod-time PROPERTIES OUTPUT_NAME getModTime)
target_folder(grass-get-mod-time "Tools")
