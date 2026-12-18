add_subdirectory(cmd)
add_subdirectory(colors)
add_subdirectory(title)
add_subdirectory(subgroup)
add_subdirectory(editgroup)
add_subdirectory(inter)

grass_install_commands(imagery-group grass-i-group)
grass_install_interactive(imagery-group grass-i-group-inter)
grass_install_frontends(imagery-group i.group)
grass_install_runtime(etc/imagery imagery-group
    grass-imagery-edit-group grass-imagery-subgroup grass-imagery-group-title
    grass-imagery-group-colors)
