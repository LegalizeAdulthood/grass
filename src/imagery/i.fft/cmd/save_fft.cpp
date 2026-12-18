#include <gis/gis_fd.h>
#include "gis.h"
#include "globals.h"

int save_fft (int total, double *data[2], double *maximum, double *minimum)
{
        int i;
        double max, min, *temp;
        char buffer[sizeof(Cellmap_real) + sizeof("cell_misc/")];

        max = *maximum;
        min = *minimum;

        char *names[] = {Cellmap_real, Cellmap_imag};
        char *elements[] = {FFTREAL, FFTIMAG};
        const int bytes = static_cast<int>(sizeof(double) * total);

        for (int component = 0; component < 2; ++component) {
                snprintf(buffer, sizeof(buffer), "cell_misc/%s", names[component]);
                const int file = G_open_new(buffer, elements[component]);
                if (file < 0)
                        G_fatal_error("Unable to open file in the cell_misc directory.");
                const int written = gis_fd_write(file, data[component], bytes);
                if (gis_fd_close(file) != 0 || written != bytes)
                        G_fatal_error("Unable to write the complete FFT array");
        }

        temp = data[0] ;
        for (i=0; i<total; i++, temp++) {
                max = (max > *temp) ? max : *temp;
                min = (min < *temp) ? min : *temp;
        }

        temp = data[1] ;
        for (i=0; i<total; i++, temp++) {
                max = (max > *temp) ? max : *temp;
                min = (min < *temp) ? min : *temp;
        }

        *maximum = max;
        *minimum = min;

	return 0;
}
