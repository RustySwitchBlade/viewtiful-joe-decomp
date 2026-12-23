/* Word-access macros from newlib's libm/common/fdlibm.h (Sun fdlibm, SunPro license),
 * for the fdlibm-derived math library at 0x801B40E4..0x801B7E04 and the runtime tail at
 * 0x801F5554..0x801F6B60 (ProDG / GCC 2.95). Only what the game's units need. */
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
#ifndef NEWLIB_FDLIBM_H
#define NEWLIB_FDLIBM_H

typedef int __int32_t;
typedef unsigned int __uint32_t;

/* A union which permits us to convert between a double and two 32 bit ints. */
typedef union {
    double value;
    struct {
        __uint32_t msw;
        __uint32_t lsw;
    } parts;
} ieee_double_shape_type;

/* Get two 32 bit ints from a double. */
#define EXTRACT_WORDS(ix0, ix1, d)  \
    do {                            \
        ieee_double_shape_type ew_u; \
        ew_u.value = (d);           \
        (ix0) = ew_u.parts.msw;     \
        (ix1) = ew_u.parts.lsw;     \
    } while (0)

/* Get the more significant 32 bit int from a double. */
#define GET_HIGH_WORD(i, d)         \
    do {                            \
        ieee_double_shape_type gh_u; \
        gh_u.value = (d);           \
        (i) = gh_u.parts.msw;       \
    } while (0)

/* Get the less significant 32 bit int from a double. */
#define GET_LOW_WORD(i, d)          \
    do {                            \
        ieee_double_shape_type gl_u; \
        gl_u.value = (d);           \
        (i) = gl_u.parts.lsw;       \
    } while (0)

/* Set a double from two 32 bit ints. */
#define INSERT_WORDS(d, ix0, ix1)   \
    do {                            \
        ieee_double_shape_type iw_u; \
        iw_u.parts.msw = (ix0);     \
        iw_u.parts.lsw = (ix1);     \
        (d) = iw_u.value;           \
    } while (0)

/* Set the more significant 32 bits of a double from an int. */
#define SET_HIGH_WORD(d, v)         \
    do {                            \
        ieee_double_shape_type sh_u; \
        sh_u.value = (d);           \
        sh_u.parts.msw = (v);       \
        (d) = sh_u.value;           \
    } while (0)

/* Set the less significant 32 bits of a double from an int. */
#define SET_LOW_WORD(d, v)          \
    do {                            \
        ieee_double_shape_type sl_u; \
        sl_u.value = (d);           \
        sl_u.parts.lsw = (v);       \
        (d) = sl_u.value;           \
    } while (0)

/* A union which permits us to convert between a float and a 32 bit int. */
typedef union {
    float value;
    __uint32_t word;
} ieee_float_shape_type;

/* Get a 32 bit int from a float. */
#define GET_FLOAT_WORD(i, d)        \
    do {                            \
        ieee_float_shape_type gf_u; \
        gf_u.value = (d);           \
        (i) = gf_u.word;            \
    } while (0)

/* Set a float from a 32 bit int. */
#define SET_FLOAT_WORD(d, i)        \
    do {                            \
        ieee_float_shape_type sf_u; \
        sf_u.word = (i);            \
        (d) = sf_u.value;           \
    } while (0)

#endif
