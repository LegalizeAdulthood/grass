#pragma once

#include <type_traits>

template<auto command>
int nviz_command(ClientData data, Tcl_Interp *interp, int argc, char **argv)
{
    if constexpr (std::is_invocable_r_v<int, decltype(command),
                                        ClientData, Tcl_Interp *, int, char **>)
        return command(data, interp, argc, argv);
    else if constexpr (std::is_invocable_r_v<int, decltype(command),
                                             Nv_data *, Tcl_Interp *, int, char **>)
        return command(static_cast<Nv_data *>(data), interp, argc, argv);
    else if constexpr (std::is_invocable_r_v<int, decltype(command), Nv_data *, Tcl_Interp *>)
        return command(static_cast<Nv_data *>(data), interp);
    else
        return command();
}

template<auto command>
Tcl_Command create_nviz_command(Tcl_Interp *interp, const char *name, ClientData data,
                                Tcl_CmdDeleteProc *delete_callback)
{
    return Tcl_CreateCommand(interp, name, nviz_command<command>, data, delete_callback);
}
