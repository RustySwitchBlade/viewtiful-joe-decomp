/* newlib libm/math/ef_rem_pio2.c: __ieee754_rem_pio2f.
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

extern float fn_801B5CF8(float x); /* fabsf */
extern int fn_801B7384(float* x, float* y, int e0, int nx, int prec, const __int32_t* ipio2); /* __kernel_rem_pio2f */

/* Table of constants for 2/pi, in 8-bit pieces */
static const __int32_t two_over_pi[198] = {
    0x000000A2, 0x000000F9, 0x00000083, 0x0000006E, 0x0000004E, 0x00000044,
    0x00000015, 0x00000029, 0x000000FC, 0x00000027, 0x00000057, 0x000000D1,
    0x000000F5, 0x00000034, 0x000000DD, 0x000000C0, 0x000000DB, 0x00000062,
    0x00000095, 0x00000099, 0x0000003C, 0x00000043, 0x00000090, 0x00000041,
    0x000000FE, 0x00000051, 0x00000063, 0x000000AB, 0x000000DE, 0x000000BB,
    0x000000C5, 0x00000061, 0x000000B7, 0x00000024, 0x0000006E, 0x0000003A,
    0x00000042, 0x0000004D, 0x000000D2, 0x000000E0, 0x00000006, 0x00000049,
    0x0000002E, 0x000000EA, 0x00000009, 0x000000D1, 0x00000092, 0x0000001C,
    0x000000FE, 0x0000001D, 0x000000EB, 0x0000001C, 0x000000B1, 0x00000029,
    0x000000A7, 0x0000003E, 0x000000E8, 0x00000082, 0x00000035, 0x000000F5,
    0x0000002E, 0x000000BB, 0x00000044, 0x00000084, 0x000000E9, 0x0000009C,
    0x00000070, 0x00000026, 0x000000B4, 0x0000005F, 0x0000007E, 0x00000041,
    0x00000039, 0x00000091, 0x000000D6, 0x00000039, 0x00000083, 0x00000053,
    0x00000039, 0x000000F4, 0x0000009C, 0x00000084, 0x0000005F, 0x0000008B,
    0x000000BD, 0x000000F9, 0x00000028, 0x0000003B, 0x0000001F, 0x000000F8,
    0x00000097, 0x000000FF, 0x000000DE, 0x00000005, 0x00000098, 0x0000000F,
    0x000000EF, 0x0000002F, 0x00000011, 0x0000008B, 0x0000005A, 0x0000000A,
    0x0000006D, 0x0000001F, 0x0000006D, 0x00000036, 0x0000007E, 0x000000CF,
    0x00000027, 0x000000CB, 0x00000009, 0x000000B7, 0x0000004F, 0x00000046,
    0x0000003F, 0x00000066, 0x0000009E, 0x0000005F, 0x000000EA, 0x0000002D,
    0x00000075, 0x00000027, 0x000000BA, 0x000000C7, 0x000000EB, 0x000000E5,
    0x000000F1, 0x0000007B, 0x0000003D, 0x00000007, 0x00000039, 0x000000F7,
    0x0000008A, 0x00000052, 0x00000092, 0x000000EA, 0x0000006B, 0x000000FB,
    0x0000005F, 0x000000B1, 0x0000001F, 0x0000008D, 0x0000005D, 0x00000008,
    0x00000056, 0x00000003, 0x00000030, 0x00000046, 0x000000FC, 0x0000007B,
    0x0000006B, 0x000000AB, 0x000000F0, 0x000000CF, 0x000000BC, 0x00000020,
    0x0000009A, 0x000000F4, 0x00000036, 0x0000001D, 0x000000A9, 0x000000E3,
    0x00000091, 0x00000061, 0x0000005E, 0x000000E6, 0x0000001B, 0x00000008,
    0x00000065, 0x00000099, 0x00000085, 0x0000005F, 0x00000014, 0x000000A0,
    0x00000068, 0x00000040, 0x0000008D, 0x000000FF, 0x000000D8, 0x00000080,
    0x0000004D, 0x00000073, 0x00000027, 0x00000031, 0x00000006, 0x00000006,
    0x00000015, 0x00000056, 0x000000CA, 0x00000073, 0x000000A8, 0x000000C9,
    0x00000060, 0x000000E2, 0x0000007B, 0x000000C0, 0x0000008C, 0x0000006B,
};

static const __int32_t npio2_hw[32] = {
    0x3FC90F00, 0x40490F00, 0x4096CB00, 0x40C90F00, 0x40FB5300, 0x4116CB00,
    0x412FED00, 0x41490F00, 0x41623100, 0x417B5300, 0x418A3A00, 0x4196CB00,
    0x41A35C00, 0x41AFED00, 0x41BC7E00, 0x41C90F00, 0x41D5A000, 0x41E23100,
    0x41EEC200, 0x41FB5300, 0x4203F200, 0x420A3A00, 0x42108300, 0x4216CB00,
    0x421D1400, 0x42235C00, 0x4229A500, 0x422FED00, 0x42363600, 0x423C7E00,
    0x4242C700, 0x42490F00,
};

static const float
    zero = 0.0000000000e+00, /* 0x00000000 */
    half = 5.0000000000e-01, /* 0x3f000000 */
    two8 = 2.5600000000e+02, /* 0x43800000 */
    invpio2 = 6.3661980629e-01, /* 0x3f22f984 */
    pio2_1 = 1.5707855225e+00, /* 0x3fc90f80 */
    pio2_1t = 1.0804334124e-05, /* 0x37354443 */
    pio2_2 = 1.0804273188e-05, /* 0x37354400 */
    pio2_2t = 6.0770999344e-11, /* 0x2e85a308 */
    pio2_3 = 6.0770943833e-11, /* 0x2e85a300 */
    pio2_3t = 6.1232342629e-17; /* 0x248d3132 */

__int32_t fn_801B65E4(float x, float* y) {
    float z, w, t, r, fn;
    float tx[3];
    __int32_t i, j, n, ix, hx;
    int e0, nx;

    GET_FLOAT_WORD(hx, x);
    ix = hx & 0x7fffffff;
    if (ix <= 0x3f490fd8) { /* |x| ~<= pi/4 , no need for reduction */
        y[0] = x;
        y[1] = 0;
        return 0;
    }
    if (ix < 0x4016cbe4) { /* |x| < 3pi/4, special case with n=+-1 */
        if (hx > 0) {
            z = x - pio2_1;
            if ((ix & 0xfffffff0) != 0x3fc90fd0) { /* 24+24 bit pi is good enough */
                y[0] = z - pio2_1t;
                y[1] = (z - y[0]) - pio2_1t;
            } else { /* near pi/2, use 24+24+24 bit pi */
                z -= pio2_2;
                y[0] = z - pio2_2t;
                y[1] = (z - y[0]) - pio2_2t;
            }
            return 1;
        } else { /* negative x */
            z = x + pio2_1;
            if ((ix & 0xfffffff0) != 0x3fc90fd0) { /* 24+24 bit pi is good enough */
                y[0] = z + pio2_1t;
                y[1] = (z - y[0]) + pio2_1t;
            } else { /* near pi/2, use 24+24+24 bit pi */
                z += pio2_2;
                y[0] = z + pio2_2t;
                y[1] = (z - y[0]) + pio2_2t;
            }
            return -1;
        }
    }
    if (ix <= 0x43490f80) { /* |x| ~<= 2^7*(pi/2), medium size */
        t = fn_801B5CF8(x);
        n = (__int32_t)(t * invpio2 + half);
        fn = (float)n;
        r = t - fn * pio2_1;
        w = fn * pio2_1t; /* 1st round good to 40 bit */
        if (n < 32 && (ix & 0xffffff00) != npio2_hw[n - 1]) {
            y[0] = r - w; /* quick check no cancellation */
        } else {
            __uint32_t high;
            j = ix >> 23;
            y[0] = r - w;
            GET_FLOAT_WORD(high, y[0]);
            i = j - ((high >> 23) & 0xff);
            if (i > 8) { /* 2nd iteration needed, good to 57 */
                t = r;
                w = fn * pio2_2;
                r = t - w;
                w = fn * pio2_2t - ((t - r) - w);
                y[0] = r - w;
                GET_FLOAT_WORD(high, y[0]);
                i = j - ((high >> 23) & 0xff);
                if (i > 25) { /* 3rd iteration need, 74 bits acc */
                    t = r;    /* will cover all possible cases */
                    w = fn * pio2_3;
                    r = t - w;
                    w = fn * pio2_3t - ((t - r) - w);
                    y[0] = r - w;
                }
            }
        }
        y[1] = (r - y[0]) - w;
        if (hx < 0) {
            y[0] = -y[0];
            y[1] = -y[1];
            return -n;
        } else
            return n;
    }
    /*
     * all other (large) arguments
     */
    if (ix >= 0x7f800000) { /* x is inf or NaN */
        y[0] = y[1] = x - x;
        return 0;
    }
    /* set z = scalbn(|x|,ilogb(x)-7) */
    e0 = (int)((ix >> 23) - 134); /* e0 = ilogb(z)-7; */
    SET_FLOAT_WORD(z, ix - ((__int32_t)e0 << 23));
    for (i = 0; i < 2; i++) {
        tx[i] = (float)((__int32_t)(z));
        z = (z - tx[i]) * two8;
    }
    tx[2] = z;
    nx = 3;
    while (tx[nx - 1] == zero)
        nx--; /* skip zero term */
    n = fn_801B7384(tx, y, e0, nx, 2, two_over_pi);
    if (hx < 0) {
        y[0] = -y[0];
        y[1] = -y[1];
        return -n;
    }
    return n;
}
