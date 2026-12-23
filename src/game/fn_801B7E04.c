/* newlib libm/common/sf_copysign.c: copysignf.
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

float fn_801B7E04(float x, float y) {
    __uint32_t ix, iy;
    GET_FLOAT_WORD(ix, x);
    GET_FLOAT_WORD(iy, y);
    ix = (ix & 0x7fffffffU) | (iy & 0x80000000U);
    SET_FLOAT_WORD(x, ix);
    return x;
}
