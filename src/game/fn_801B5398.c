/* newlib libm/math/s_sin.c: sin.
 * Built with libm's own compiler and flags (configure.py, tools/prodg_libm.py). */
/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 */
#include "newlib_fdlibm.h"

extern double fn_801B6040(double x, double y, int iy);  /* __kernel_sin */
extern double fn_801B5F4C(double x, double y);          /* __kernel_cos */
extern __int32_t fn_801B60EC(double x, double* y);      /* __ieee754_rem_pio2 */

double fn_801B5398(double x) {
    double y[2], z = 0.0;
    __int32_t n, ix;

    GET_HIGH_WORD(ix, x);

    /* |x| ~< pi/4 */
    ix &= 0x7fffffff;
    if (ix <= 0x3fe921fb)
        return fn_801B6040(x, z, 0);

    /* sin(Inf or NaN) is NaN */
    else if (ix >= 0x7ff00000)
        return x - x;

    /* argument reduction needed */
    else {
        n = fn_801B60EC(x, y);
        switch (n & 3) {
            case 0: return fn_801B6040(y[0], y[1], 1);
            case 1: return fn_801B5F4C(y[0], y[1]);
            case 2: return -fn_801B6040(y[0], y[1], 1);
            default: return -fn_801B5F4C(y[0], y[1]);
        }
    }
}
