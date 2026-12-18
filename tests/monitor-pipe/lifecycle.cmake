set(mapset "${scratch}/database/xy/PERMANENT")
file(MAKE_DIRECTORY "${mapset}" "${scratch}/etc" "${scratch}/driver")
set(region [=[proj: 0
zone: 0
north: 2
south: 0
east: 3
west: 0
rows: 2
cols: 3
e-w resol: 1
n-s resol: 1
]=])
file(WRITE "${mapset}/DEFAULT_WIND" "${region}")
file(WRITE "${mapset}/WIND" "${region}")
file(WRITE "${scratch}/gisrc"
    "GISDBASE: ${scratch}/database\nLOCATION_NAME: xy\nMAPSET: PERMANENT\n")
set(ENV{GISRC} "${scratch}/gisrc")
set(ENV{GISBASE} "${scratch}")
unset(ENV{MONITOR_OVERRIDE})

# The fixture copies the executables away from their app-local DLLs.
cmake_path(GET start PARENT_PATH helper_directory)
cmake_path(GET backend PARENT_PATH backend_directory)
set(ENV{PATH} "${helper_directory};${backend_directory};$ENV{PATH}")

string(RANDOM LENGTH 9 ALPHABET 0123456789abcdef suffix)
set(monitor "fixture-${suffix}")
file(COPY_FILE "${backend}" "${scratch}/driver/test monitor.exe")
file(COPY_FILE "${start}" "${scratch}/etc/mon.start.exe")
file(COPY_FILE "${stop}" "${scratch}/etc/mon.stop.exe")
file(COPY_FILE "${status}" "${scratch}/etc/mon.status.exe")
file(WRITE "${scratch}/etc/monitorcap"
    "${monitor}:driver/test monitor:Monitor fixture:unused::none\n")

foreach(attempt RANGE 1 2)
    execute_process(COMMAND "${controller}" -s "start=${monitor}"
        COMMAND_ERROR_IS_FATAL ANY)
    execute_process(COMMAND "${controller}" -L OUTPUT_VARIABLE monitors
        COMMAND_ERROR_IS_FATAL ANY)
    execute_process(COMMAND "${controller}" "stop=${monitor}"
        COMMAND_ERROR_IS_FATAL ANY)
    if(NOT monitors MATCHES "${monitor}.*running")
        message(FATAL_ERROR "Monitor status missing: ${monitors}")
    endif()
endforeach()
