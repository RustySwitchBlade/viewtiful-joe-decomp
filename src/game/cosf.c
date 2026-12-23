/* newlib libm/math/sf_cos.c: cosf.
 * Built with libm's own compiler and flags (configure.py, tools/prodg_libm.py).
 * `one` is unused in newlib too; its label gives symbols.txt a name for where it stands. */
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

extern float fn_801B6538(float x, float y, int iy);  /* __kernel_sinf */
extern float fn_801B6450(float x, float y);          /* __kernel_cosf */
extern __int32_t fn_801B65E4(float x, float* y);      /* __ieee754_rem_pio2f */

static const float one __asm__("sf_cos_one") = 1.0;

float cosf(float x) {
    float y[2], z = 0.0;
    __int32_t n, ix;

    GET_FLOAT_WORD(ix, x);

    /* |x| ~< pi/4 */
    ix &= 0x7fffffff;
    if (ix <= 0x3f490fd8)
        return fn_801B6450(x, z);

    /* cos(Inf or NaN) is NaN */
    else if (ix >= 0x7f800000)
        return x - x;

    /* argument reduction needed */
    else {
        n = fn_801B65E4(x, y);
        switch (n & 3) {
            case 0: return fn_801B6450(y[0], y[1]);
            case 1: return -fn_801B6538(y[0], y[1], 1);
            case 2: return -fn_801B6450(y[0], y[1]);
            default: return fn_801B6538(y[0], y[1], 1);
        }
    }
}
