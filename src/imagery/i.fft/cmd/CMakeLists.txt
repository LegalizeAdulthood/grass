add_executable(grass-i-fft fftmain.cpp orig_wind.cpp save_fft.cpp fft_colors.cpp)
add_executable(grass-i-ifft ifftmain.cpp orig_wind.cpp)
foreach(command IN ITEMS fft ifft)
    set(target "grass-i-${command}")
    target_link_libraries("${target}" PRIVATE grass-gis grass-gmath)
    target_include_directories("${target}" PRIVATE "${PROJECT_SOURCE_DIR}/src/libes/gis/private")
    set_target_properties("${target}" PROPERTIES
        OUTPUT_NAME "i.${command}"
        RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
    target_folder("${target}" "Imagery")
endforeach()
grass_install_commands(imagery-fourier grass-i-fft grass-i-ifft)
