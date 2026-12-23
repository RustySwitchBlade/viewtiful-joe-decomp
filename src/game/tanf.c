/* newlib libm/math/sf_tan.c: tanf.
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

extern float fn_801F6518(float x, float y, int iy);  /* __kernel_tanf */
extern __int32_t fn_801B65E4(float x, float* y);     /* __ieee754_rem_pio2f */

float tanf(float x) {
    float y[2], z = 0.0;
    __int32_t n, ix;

    GET_FLOAT_WORD(ix, x);

    /* |x| ~< pi/4 */
    ix &= 0x7fffffff;
    if (ix <= 0x3f490fda)
        return fn_801F6518(x, z, 1);

    /* tan(Inf or NaN) is NaN */
    else if (ix >= 0x7f800000)
        return x - x;

    /* argument reduction needed */
    else {
        n = fn_801B65E4(x, y);
        return fn_801F6518(y[0], y[1], 1 - ((n & 1) << 1)); /*  1 -- n even, -1 -- n odd */
    }
}
