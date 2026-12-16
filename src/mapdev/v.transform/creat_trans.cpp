/*
****************************************************************************
*
* MODULE:       v.transform
* AUTHOR(S):    See other files as well...
*               Eric G. Miller <egm2@jps.net>
* PURPOSE:      To transform a vector layer's coordinates via a set of tie
*               points.
* COPYRIGHT:    (C) 2002 by the GRASS Development Team
*
*               This program is free software under the GNU General Public
*   	    	License (>=v2). Read the file COPYING that comes with GRASS
*   	    	for details.
*
*****************************************************************************/

/*
*  create_transform_conversion () - main driver routine to prepare
*    the transformation equation.
*
*  yes_no_quest(s)  -  ask the user a yes, no question.
*     returns:   1 for yes, 0 for no
*  Written by the GRASS Team, 02/16/90, -mh.
*/

#include <iostream>

#include "terminal_points.h"

static bool confirm_residuals(bool &accepted)
{
    std::string answer;
    for (;;) {
        fputs("\nIf satisfied with the residuals, enter 'y', else 'n' and <Return>: ", stdout);
        fflush(stdout);
        if (!std::getline(std::cin, answer))
            return false;
        if (!answer.empty()) {
            const char choice = answer.front();
            if (choice == 'y' || choice == 'Y' || choice == 'n' || choice == 'N') {
                accepted = choice == 'y' || choice == 'Y';
                return true;
            }
        }
        puts("Please answer yes or no.");
    }
}

static bool wait_for_enter()
{
    fputs("\nHit <Return> to continue ", stdout);
    fflush(stdout);
    std::string answer;
    return static_cast<bool>(std::getline(std::cin, answer));
}

bool create_transform_from_user()
{
    RegistrationForm form = {};
    std::vector<ControlPoint> points;

    /* Return to the same control points if the user wants to adjust the fit. */
    for (;;) {
        const RegistrationStatus entered = ask_transform_coor(form, points);
        if (entered == RegistrationStatus::canceled)
            return false;
        if (entered == RegistrationStatus::invalid) {
            if (!wait_for_enter())
                return false;
            continue;
        }

        const ControlPointFit fit = fit_control_points(points);
        if (fit.status != FitStatus::success) {
            printf("Number of points that have been entered: %zu\n%s\n",
                   points.size(), control_fit_error(fit.status));
            if (!wait_for_enter())
                return false;
            continue;
        }

        print_transform_residuals(stdout, points, fit);
        bool accepted = false;
        if (!confirm_residuals(accepted))
            return false;
        if (accepted)
            return true;
    }
}
