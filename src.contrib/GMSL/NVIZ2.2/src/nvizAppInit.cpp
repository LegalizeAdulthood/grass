/*
 * This file for the most part has been munged from the tk3.6/4.0
 * distribution and modified to work with Nviz.  The main function is
 * defined in tkMain.c
 */

#include "tk.h"
#include <togl.h>
#include "interface.h"
#include <filesystem>
#include <string>



Tk_Window mainWindow;

void create_cb(Togl *widget);
void reshape_cb(Togl *widget);
void display_cb(Togl *widget);
void destroy_cb(void);

template<void (*callback)(Togl *)>
static int handle_widget(ClientData data, Tcl_Interp *interp, int count,
                         Tcl_Obj *const arguments[])
{
    Togl *widget = nullptr;
    if (count != 2) {
        Tcl_WrongNumArgs(interp, 1, arguments, "widget");
        return TCL_ERROR;
    }
    if (Togl_GetToglFromObj(interp, arguments[1], &widget) != TCL_OK)
        return TCL_ERROR;
    callback(widget);
    return TCL_OK;
}

static int destroy_widget(ClientData data, Tcl_Interp *interp, int count,
                          Tcl_Obj *const arguments[])
{
    // Togl has already deleted the widget command when it calls this hook.
    destroy_cb();
    return TCL_OK;
}

  /* added 3-12-99 to conform with 8.0.4 */
/*
 * The following variable is a special hack that is needed in order for
 * Sun shared libraries to be used for Tcl.
*/

/* The Tcl 8.6 libraries no longer need the matherr link reference. */

/*
 *----------------------------------------------------------------------
 *
 * RunScripts
 *
 *	This idle handler is used to run active scripts in background.
 *
 * Results:
 *
 * Side effects:
 *
 *----------------------------------------------------------------------
 */

static void RunScripts(ClientData clientData)
{
    Tcl_GlobalEval(static_cast<Tcl_Interp *>(clientData), "PlayNextLine");
}



/*
 *----------------------------------------------------------------------
 *
 * NVIZ_AppInit -- (based on tclAppInit)
 *
 *	This procedure performs application-specific initialization.
 *	Most applications, especially those that incorporate additional
 *	packages, will have their own version of this procedure.
 *
 * Results:
 *	Returns a standard Tcl completion code, and leaves an error
 *	message in interp->result if an error occurs.
 *
 * Side effects:
 *	Depends on the startup script.
 *
 *----------------------------------------------------------------------
 */

int NVIZ_AppInit(Tcl_Interp * interp	/* Interpreter for application. */
    )
{

    /*
     * Call the init procedures for included packages.  Each call should
     * look like this:
     *
     * if (Mod_Init(interp) == TCL_ERROR) {
     *     return TCL_ERROR;
     * }
     *
     * where "Mod" is the name of the module.
     */

    const std::filesystem::path runtime = std::filesystem::path(G_gisbase()) / "etc/nviz2.2";
    const std::filesystem::path tcl_scripts = runtime / "tcl8.6";
    const std::filesystem::path tk_scripts = runtime / "tk8.6";
    if (std::filesystem::is_directory(tcl_scripts) && !Tcl_GetVar2(interp, "env", "TCL_LIBRARY", 0))
        Tcl_SetVar2(interp, "env", "TCL_LIBRARY", tcl_scripts.string().c_str(), TCL_GLOBAL_ONLY);
    if (std::filesystem::is_directory(tk_scripts) && !Tcl_GetVar2(interp, "env", "TK_LIBRARY", 0))
        Tcl_SetVar2(interp, "env", "TK_LIBRARY", tk_scripts.string().c_str(), TCL_GLOBAL_ONLY);

    if (Tcl_Init(interp) == TCL_ERROR) {
	return TCL_ERROR;
    }

    if (Tk_Init(interp) == TCL_ERROR) {
	return TCL_ERROR;
    }

    /* added 3-12-99 to conform with 8.0.4 */
    mainWindow = Tk_MainWindow(interp);
    Tcl_StaticPackage(interp, "Tk", Tk_Init, Tk_SafeInit);

/*
  if (TkGLX_Init(interp, mainWindow) == TCL_ERROR) {
    return TCL_ERROR;
  }
*/

    if (Togl_Init(interp) == TCL_ERROR) {
	return TCL_ERROR;
    }

    /*
     * Specify the C callback functions for widget creation, display,
     * and reshape.
     */
    Tcl_CreateObjCommand(interp, "Nv_create_canvas", handle_widget<create_cb>, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "Nv_draw_canvas", handle_widget<display_cb>, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "Nv_resize_canvas", handle_widget<reshape_cb>, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "Nv_destroy_canvas", destroy_widget, nullptr, nullptr);

    /*
     * Call Tcl_CreateCommand for application-specific commands, if
     * they weren't already created by the init procedures called above.
     */

    /*
     * Added 26-Feb-2000 by Philip Warner so we can remove tkSpecialWait
     * Uncomment the line below if you want scripts to run in background...
     */
/*
  Tk_DoWhenIdle(RunScripts, interp);
*/

    /*
     * Specify a user-specific startup file to invoke if the application
     * is run interactively.  Typically the startup file is "~/.apprc"
     * where "app" is the name of the application.  If this line is deleted
     * then no user-specific startup file will be run under any conditions.
     */

    /* added 3-12-99 to conform with 8.0.4 */
    Tcl_SetVar(interp, "tcl_rcFileName", "~/.nvizrc", TCL_GLOBAL_ONLY);

    return Ninit(interp, mainWindow);
}
