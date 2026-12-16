if(CMAKE_HOST_WIN32)
    find_package(BISON 3.0 QUIET)
    find_package(FLEX QUIET)
    if(NOT BISON_FOUND OR NOT FLEX_FOUND)
        include(FetchContent)
        FetchContent_Declare(grass_winflexbison
            URL "https://github.com/lexxmark/winflexbison/releases/download/v2.5.25/win_flex_bison-2.5.25.zip"
            URL_HASH SHA256=8d324b62be33604b2c45ad1dd34ab93d722534448f55a16ca7292de32b6ac135
            DOWNLOAD_EXTRACT_TIMESTAMP FALSE)
        FetchContent_MakeAvailable(grass_winflexbison)

        if(NOT BISON_FOUND)
            set(BISON_ROOT "${grass_winflexbison_SOURCE_DIR}")
            unset(BISON_EXECUTABLE CACHE)
            set(BISON_EXECUTABLE "${BISON_ROOT}/win_bison.exe"
                CACHE FILEPATH "Windows host Bison executable")
        endif()
        if(NOT FLEX_FOUND)
            unset(FLEX_EXECUTABLE CACHE)
            set(FLEX_EXECUTABLE "${grass_winflexbison_SOURCE_DIR}/win_flex.exe"
                CACHE FILEPATH "Windows host Flex executable")
        endif()
    endif()
endif()
