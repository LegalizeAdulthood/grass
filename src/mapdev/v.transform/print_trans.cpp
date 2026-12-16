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


#include "control_points.h"

void print_transform_residuals(FILE *output, const std::vector<ControlPoint> &points,
                               const ControlPointFit &fit)
{
    if (fit.status != FitStatus::success)
        return;
    fputs("\n\n\n                          CHECK MAP RESIDUALS\n\n"
          "                Current Map                  New Map\n"
          " POINT      X coord    Y coord  |        X coord   Y coord    |      residuals\n\n",
          output);

    for (std::size_t i = 0; i < points.size(); ++i) {
        const ControlPoint &point = points[i];
        fprintf(output, " %2zu.  %12.2f %12.2f | %12.2f   %12.2f | %12.2f\n",
                i + 1, point.source_x, point.source_y, point.target_x, point.target_y,
                fit.residuals[i]);
    }
    fprintf(output, "\n\n  Number of points: %zu\n  Residual mean average   : %f\n",
            points.size(), fit.rms);
}
