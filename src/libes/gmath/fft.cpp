/***** Fast Fourier Transformation of Two Dimensional Satellite Data *****/

#include <fftw3.h>

#include <cmath>
#include <cstddef>
#include "gmath.h"

/*****************************************************************************
 *                                                                           *
 * Fast Fourier Transform Routine for two-dimensional array                  *
 *                                                                           *
 * Input arguments: i_sign - direction of transform :                        *
 *                                -1 -> transform, +1 -> inverse transform   *
 *                  DATA   - pointer to a complex linear array in row major  *
 *                           order containing the data and the result.       *
 *                  NN     - value of DATA dimension  (dimc*dimr)            *
 *                  dimc   - value of image column dimension (max power of 2)*
 *                  dimr   - value of image row dimension (max power of 2)   *
 *                                                                           *
 * Note: if passing real data to fft() forward transform (especially when    *
 *       using fft() in a loop), you have to explicitly (re-)initialise the  *
 *       imaginary part to zero (DATA[1][i]=0.0)                             *
 *                                                                           *
 *****************************************************************************/

int fft(int i_sign, double *data[2], int size, int dimc, int dimr)
{
    if (size <= 0 || dimc <= 0 || dimr <= 0 ||
        size % dimr != 0 || size / dimr != dimc)
        return -1;

    fftw_complex *values = fftw_alloc_complex(static_cast<std::size_t>(size));
    if (!values)
        return -1;

    const int direction = i_sign < 0 ? FFTW_FORWARD : FFTW_BACKWARD;
    fftw_plan plan = fftw_plan_dft_2d(dimc, dimr, values, values,
                                     direction, FFTW_ESTIMATE);
    if (!plan)
    {
        fftw_free(values);
        return -1;
    }

    for (int i = 0; i < size; ++i)
    {
        values[i][0] = data[0][i];
        values[i][1] = data[1][i];
    }

    fftw_execute(plan);
    fftw_destroy_plan(plan);

    const double norm = 1.0 / std::sqrt(size);
    for (int i = 0; i < size; ++i)
    {
        data[0][i] = values[i][0] * norm;
        data[1][i] = values[i][1] * norm;
    }
    fftw_free(values);
    return 0;
}
