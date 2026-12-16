set(arc_import_sources
    Col.cpp CountCats.cpp CountLines.cpp DO_txt_file.cpp FindAtt_Cat.cpp
    FindIDColumn.cpp GenToDig.cpp process_inp.cpp)

add_executable(grass-v-in-arc
    ${arc_import_sources}
    A_labs_cmd.cpp Build_cmd.cpp L_labs_cmd.cpp main_cmd.cpp)
set_target_properties(grass-v-in-arc PROPERTIES
    OUTPUT_NAME v.in.arc
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")

add_executable(grass-v-in-arc-inter
    ${arc_import_sources}
    A_labs_inter.cpp Build_inter.cpp L_labs_inter.cpp main_inter.cpp)
set_target_properties(grass-v-in-arc-inter PROPERTIES
    OUTPUT_NAME v.in.arc
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")

foreach(target IN ITEMS grass-v-in-arc grass-v-in-arc-inter)
    target_link_libraries(${target} PRIVATE
        grass-vect32 grass-dig-atts grass-gis)
    target_folder(${target} "Vector")
endforeach()
