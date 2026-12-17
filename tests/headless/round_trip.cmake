set(location "${scratch}/database/check")
set(mapset "${location}/PERMANENT")
file(REMOVE_RECURSE "${mapset}")
file(MAKE_DIRECTORY "${mapset}")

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
file(WRITE "${scratch}/GISRC"
    "GISDBASE: ${scratch}/database\nLOCATION_NAME: check\nMAPSET: PERMANENT\n")
set(ENV{GISRC} "${scratch}/GISRC")
set(ENV{GISBASE} "${gisbase}")
unset(ENV{MONITOR_OVERRIDE})
execute_process(COMMAND "${gisenv}" get=MAPSET OUTPUT_VARIABLE current_mapset
    OUTPUT_STRIP_TRAILING_WHITESPACE COMMAND_ERROR_IS_FATAL ANY)
if(NOT current_mapset STREQUAL "PERMANENT")
    message(FATAL_ERROR "Unexpected GIS mapset: ${current_mapset}")
endif()

set(input "${scratch}/input.asc")
file(WRITE "${input}" [=[north: 2
south: 0
east: 3
west: 0
rows: 2
cols: 3
11 * 13
21 22 23
]=])
execute_process(COMMAND "${importer}" "input=${input}" output=fixture
    COMMAND_ERROR_IS_FATAL ANY)
execute_process(COMMAND "${exporter}" input=fixture
    OUTPUT_VARIABLE output COMMAND_ERROR_IS_FATAL ANY)

string(REGEX REPLACE "[ \t\r\n]+" " " output "${output}")
string(STRIP "${output}" output)
set(expected "north: 2 south: 0 east: 3 west: 0 rows: 2 cols: 3 11 * 13 21 22 23")
if(NOT output STREQUAL expected)
    message(FATAL_ERROR "Raster round trip produced: ${output}")
endif()
