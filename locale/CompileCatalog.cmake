# Older Russian catalogs identify their KOI8-R text as "8-bit".
# Normalize the metadata in a build-tree copy before running msgfmt.
file(READ "${input}" contents)
string(REPLACE "\r\n" "\n" contents "${contents}")
string(REPLACE "charset=8-bit" "charset=KOI8-R" contents "${contents}")
string(REPLACE "Content-Transfer-Encoding: koi8" "Content-Transfer-Encoding: 8bit"
    contents "${contents}")
if(input MATCHES "/ru/LC_MESSAGES/")
    string(REPLACE [=[Content-Type: text/plain\n]=]
        [=[Content-Type: text/plain; charset=KOI8-R\n]=] contents "${contents}")
    string(REPLACE [=[Content-Type: text/plain;\n]=]
        [=[Content-Type: text/plain; charset=KOI8-R\n]=] contents "${contents}")
endif()
set(fuzzy_header [=[#, fuzzy
msgid ""
msgstr ""]=])
set(catalog_header [=[msgid ""
msgstr ""]=])
string(REPLACE "${fuzzy_header}" "${catalog_header}" contents "${contents}")
set(normalized "${output}.po")
file(WRITE "${normalized}" "${contents}")
execute_process(COMMAND "${msgfmt}" -o "${output}.tmp" "${normalized}"
    COMMAND_ERROR_IS_FATAL ANY)
file(RENAME "${output}.tmp" "${output}")
