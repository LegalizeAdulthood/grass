include(CheckCXXSymbolExists)
check_cxx_symbol_exists(execvp "unistd.h" HAVE_EXECVP)
check_cxx_symbol_exists(fork "unistd.h" HAVE_FORK)
check_cxx_symbol_exists(waitpid "sys/wait.h" HAVE_WAITPID)
check_cxx_symbol_exists(_spawnvp "process.h" HAVE_SPAWNVP)

function(target_process_features target)
    target_compile_definitions("${target}" PRIVATE
        GRASS_EXECUTABLE_SUFFIX="${CMAKE_EXECUTABLE_SUFFIX}"
        $<$<AND:$<BOOL:${HAVE_EXECVP}>,$<BOOL:${HAVE_FORK}>,$<BOOL:${HAVE_WAITPID}>>:HAVE_FORK_EXEC_WAIT>
        $<$<BOOL:${HAVE_SPAWNVP}>:HAVE_SPAWNVP>)
    target_include_directories("${target}" PRIVATE "${CMAKE_CURRENT_FUNCTION_LIST_DIR}")
endfunction()
