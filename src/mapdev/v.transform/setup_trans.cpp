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
*  Functions in this file:
*     setup_transform ( n_points)
*         returns:  ALL_OK, POINTS_NOT_SPREAD, NEED_MORE_POINTS
*     init_transform_arrays()
*     print_transform_error(stat)
*
*  Written by the GRASS Team, 02/16/90, -mh .
*/


#include <array>

#include "libtrans.h"
#include "control_points.h"

ControlPointFit fit_control_points(const std::vector<ControlPoint> &points)
{
    if (points.size() < minimum_control_points)
        return {FitStatus::too_few_points, {}, 0};
    if (points.size() > maximum_control_points)
        return {FitStatus::too_many_points, {}, 0};

    std::array<double, maximum_control_points> ax = {}, ay = {}, bx = {}, by = {};
    std::array<int, maximum_control_points> use = {};
    const int count = static_cast<int>(points.size());
    for (int i = 0; i < count; ++i) {
        ax[i] = points[i].source_x;
        ay[i] = points[i].source_y;
        bx[i] = points[i].target_x;
        by[i] = points[i].target_y;
        use[i] = 1;
    }

    /* Fit the control points, then compute their residuals in the new map. */
    const int status = compute_transformation_coef(ax.data(), ay.data(), bx.data(), by.data(),
                                                    use.data(), count);
    if (status == -2)
        return {FitStatus::too_few_points, {}, 0};
    if (status != 1)
        return {FitStatus::points_too_close, {}, 0};

    ControlPointFit fit = {FitStatus::success, std::vector<double>(count), 0};
    residuals_a_predicts_b(ax.data(), ay.data(), bx.data(), by.data(), use.data(), count,
                           fit.residuals.data(), &fit.rms);
    return fit;
}

const char *control_fit_error(FitStatus status)
{
    switch (status) {
    case FitStatus::too_few_points:
        return "You need at least 4 control points.";
    case FitStatus::too_many_points:
        return "You can enter at most 10 control points.";
    case FitStatus::points_too_close:
        return "The control points are not spread out enough.";
    case FitStatus::success:
        return "";
    }
    return "";
}
