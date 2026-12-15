/******************************************************************************
 * $Id$
 *
 * Project:  GRASS
 * Purpose:  Include file for GRASS modules that use the PROJ.4
 *           wrapper functions
 *
 ******************************************************************************
 * Copyright (c) 2000, GRASS Development Team
 *
 * Permission is hereby granted, free of charge, to any person obtaining a
 * copy of this software and associated documentation files (the "Software"),
 * to deal in the Software without restriction, including without limitation
 * the rights to use, copy, modify, merge, publish, distribute, sublicense,
 * and/or sell copies of the Software, and to permit persons to whom the
 * Software is furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included
 * in all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS
 * OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL
 * THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
 * FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
 * DEALINGS IN THE SOFTWARE.
 *****************************************************************************/

#include "config.h"
#ifdef USE_PROJ
  #include <proj_api.h>
#else
  #include "gproj_api.h"
#endif

struct pj_info {
      projPJ      pj;
      double meters;
      int    zone;
      char   proj[100];
};

#ifdef __cplusplus
extern "C" {
#endif

/* do_proj.c */
int pj_do_proj(double *east, double *north, struct pj_info *input, struct pj_info *output);
int pj_do_transform(int count, double *east, double *north, double *height,
                    struct pj_info *input, struct pj_info *output);

/* get_proj.c */
struct Key_Value;
int pj_get_kv(struct pj_info *info, struct Key_Value *projection, struct Key_Value *units);
int pj_get_string(struct pj_info *info, char *parameters);
int pj_zero_proj(struct pj_info *info);
const char *set_proj_lib(const char *name);
int pj_print_proj_params(struct pj_info *iproj, struct pj_info *oproj);

#ifdef __cplusplus
}
#endif
