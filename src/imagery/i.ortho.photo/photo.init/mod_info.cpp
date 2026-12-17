#include <stdio.h>
#include <cmath>
#include "vask.h"
#include "orthophoto.h"

bool edit_exposure(Ortho_Camera_Exp_Init *init_info)
{
   double omega_deg, phi_deg, kappa_deg;
   double omega_var, phi_var, kappa_var;

        constexpr double radians_per_degree = 0.01745329251994329577;
        constexpr double degrees_per_radian = 1 / radians_per_degree;

        /* convert from radians to degrees */
        omega_deg   = init_info->omega_init * degrees_per_radian;
        phi_deg     = init_info->phi_init   * degrees_per_radian;
        kappa_deg   = init_info->kappa_init * degrees_per_radian;

        omega_var   = init_info->omega_var * degrees_per_radian;
        phi_var     = init_info->phi_var   * degrees_per_radian;
        kappa_var   = init_info->kappa_var * degrees_per_radian;


    while (true)
    {

        V_clear() ;
        V_line(1,"                   Please provide the following information:") ;
        V_line(2,"+------------------------------------------------------------------------------+");
        V_line(4,"     Initial Camera Exposure X-coordinate Meters:");
        V_line(5,"     Initial Camera Exposure Y-coordinate Meters:");
        V_line(6,"     Initial Camera Exposure Z-coordinate Meters:");
        V_line(7,"     Initial Camera Omega (roll) degrees:");
        V_line(8,"     Initial Camera Phi  (pitch) degrees:");
        V_line(9,"     Initial Camera Kappa  (yaw) degrees:");

        V_line(11,"     Apriori standard deviation X-coordinate Meters:");
        V_line(12,"     Apriori standard deviation Y-coordinate Meters:");
        V_line(13,"     Apriori standard deviation Z-coordinate Meters:");
        V_line(14,"     Apriori standard deviation Omega (roll) degrees:");
        V_line(15,"     Apriori standard deviation Phi  (pitch) degrees:");
        V_line(16,"     Apriori standard deviation Kappa  (yaw) degrees:");

        V_line(18,"     Use these values at run time? (1=yes, 0=no)");
        V_line(19,"+------------------------------------------------------------------------------+");

        V_ques( &(init_info->XC_init),     'd', 4,  60, 15-1) ;
        V_ques( &(init_info->YC_init),     'd', 5,  60, 15-1) ;
        V_ques( &(init_info->ZC_init),     'd', 6,  60, 15-1) ;

        V_ques( &omega_deg,  'd', 7,  60, 15-1) ;
        V_ques( &phi_deg,    'd', 8,  60, 15-1) ;
        V_ques( &kappa_deg,  'd', 9,  60, 15-1) ;

        V_ques( &(init_info->XC_var),      'd',11,  60, 15-1) ;
        V_ques( &(init_info->YC_var),      'd',12,  60, 15-1) ;
        V_ques( &(init_info->ZC_var),      'd',13,  60, 15-1) ;

        V_ques( &omega_var,   'd',14,  60, 15-1) ;
        V_ques( &phi_var,     'd',15,  60, 15-1) ;
        V_ques( &kappa_var,   'd',16,  60, 15-1) ;
        V_ques( &(init_info->status),      'i',18,  60, 2) ;

        V_intrpt_ok();
        if (!V_call())
            return false;

        const double coordinates[] = {init_info->XC_init, init_info->YC_init, init_info->ZC_init,
                                      omega_deg, phi_deg, kappa_deg};
        const double deviations[] = {init_info->XC_var, init_info->YC_var, init_info->ZC_var,
                                     omega_var, phi_var, kappa_var};
        bool valid = init_info->status == 0 || init_info->status == 1;
        for (const double coordinate : coordinates)
            valid = valid && std::isfinite(coordinate);
        for (const double deviation : deviations)
            valid = valid && std::isfinite(deviation) && (init_info->status == 0 || deviation > 0);
        if (valid)
            break;
        G_warning("Enter finite values and positive deviations for an enabled exposure");
    }

        /* convert back to radians */
        init_info->omega_init = omega_deg * radians_per_degree;
        init_info->phi_init   = phi_deg   * radians_per_degree;
        init_info->kappa_init = kappa_deg * radians_per_degree;

        init_info->omega_var = omega_var * radians_per_degree;
        init_info->phi_var   = phi_var   * radians_per_degree;
        init_info->kappa_var = kappa_var * radians_per_degree;

        return true;
}
