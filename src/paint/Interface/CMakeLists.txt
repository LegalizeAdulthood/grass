add_subdirectory(applib)

if(TARGET grass-paint-applib)
    add_subdirectory(driverlib)
    add_subdirectory(shell)
endif()
