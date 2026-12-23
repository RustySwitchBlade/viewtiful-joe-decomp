/* newlib libm/math/e_atan2.c: __ieee754_atan2.
 * Built with libm's own compiler and flags (configure.py, tools/prodg_libm.py).
 * The constants are folded into the code; the label on the first gives symbols.txt a name for where they stand. */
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

extern double fabs(double x);
extern double fn_801B503C(double x); /* atan */

static const double
    tiny __asm__("e_atan2_tiny") = 1.0e-300, /* 0x01A56E1F, 0xC2F8F359 */
    zero = 0.0, /* 0x00000000, 0x00000000 */
    pi_o_4 = 7.8539816339744827900E-01, /* 0x3FE921FB, 0x54442D18 */
    pi_o_2 = 1.5707963267948965580E+00, /* 0x3FF921FB, 0x54442D18 */
    pi = 3.1415926535897931160E+00, /* 0x400921FB, 0x54442D18 */
    pi_lo = 1.2246467991473531772E-16; /* 0x3CA1A626, 0x33145C07 */

double fn_801B4340(double y, double x) {
    double z;
    __int32_t k, m, hx, hy, ix, iy;
    __uint32_t lx, ly;

    EXTRACT_WORDS(hx, lx, x);
    ix = hx & 0x7fffffff;
    EXTRACT_WORDS(hy, ly, y);
    iy = hy & 0x7fffffff;
    if (((ix | ((lx | -lx) >> 31)) > 0x7ff00000) || ((iy | ((ly | -ly) >> 31)) > 0x7ff00000)) /* x or y is NaN */
        return x + y;
    if (((hx - 0x3ff00000) | lx) == 0) /* x=1.0 */
        return fn_801B503C(y);
    m = ((hy >> 31) & 1) | ((hx >> 30) & 2); /* 2*sign(x)+sign(y) */

    /* when y = 0 */
    if ((iy | ly) == 0) {
        switch (m) {
            case 0:
            case 1: return y;          /* atan(+-0,+anything)=+-0 */
            case 2: return pi + tiny;  /* atan(+0,-anything) = pi */
            case 3: return -pi - tiny; /* atan(-0,-anything) =-pi */
        }
    }
    /* when x = 0 */
    if ((ix | lx) == 0)
        return (hy < 0) ? -pi_o_2 - tiny : pi_o_2 + tiny;

    /* when x is INF */
    if (ix == 0x7ff00000) {
        if (iy == 0x7ff00000) {
            switch (m) {
                case 0: return pi_o_4 + tiny;        /* atan(+INF,+INF) */
                case 1: return -pi_o_4 - tiny;       /* atan(-INF,+INF) */
                case 2: return 3.0 * pi_o_4 + tiny;  /*atan(+INF,-INF)*/
                case 3: return -3.0 * pi_o_4 - tiny; /*atan(-INF,-INF)*/
            }
        } else {
            switch (m) {
                case 0: return zero;       /* atan(+...,+INF) */
                case 1: return -zero;      /* atan(-...,+INF) */
                case 2: return pi + tiny;  /* atan(+...,-INF) */
                case 3: return -pi - tiny; /* atan(-...,-INF) */
            }
        }
    }
    /* when y is INF */
    if (iy == 0x7ff00000)
        return (hy < 0) ? -pi_o_2 - tiny : pi_o_2 + tiny;

    /* compute y/x */
    k = (iy - ix) >> 20;
    if (k > 60)
        z = pi_o_2 + 0.5 * pi_lo; /* |y/x| >  2**60 */
    else if (hx < 0 && k < -60)
        z = 0.0; /* |y|/x < -2**60 */
    else
        z = fn_801B503C(fabs(y / x)); /* safe to do y/x */
    switch (m) {
        case 0: return z; /* atan(+,+) */
        case 1: {
            __uint32_t zh;
            GET_HIGH_WORD(zh, z);
            SET_HIGH_WORD(z, zh ^ 0x80000000);
        }
            return z;                     /* atan(-,+) */
        case 2: return pi - (z - pi_lo);  /* atan(+,-) */
        default: return (z - pi_lo) - pi; /* case 3: atan(-,-) */
    }
}
