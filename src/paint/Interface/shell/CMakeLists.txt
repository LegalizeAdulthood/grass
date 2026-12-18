configure_file(driver.shell driver.shell @ONLY NEWLINE_STYLE UNIX)
install(PROGRAMS "${CMAKE_CURRENT_BINARY_DIR}/driver.shell"
    DESTINATION etc/paint COMPONENT print-tools)
