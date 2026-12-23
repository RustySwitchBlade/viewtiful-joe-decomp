/* GCC 2.95.3 libgcc2.c (L_lshrdi3): __lshrdi3.  See include/libgcc2_di.h. */
/* Part of GNU CC. Copyright (C) 1989, 92-97, 1998 Free Software Foundation, Inc.
 * GNU General Public License, version 2 or later, with an exception for programs linked with this library:
 * LICENSES/libgcc.txt, LICENSES/GPL-2.0.txt. */
#include "libgcc2_di.h"
#define BITS_PER_UNIT 8

DItype __lshrdi3(DItype u, word_type b) {
    DIunion w;
    word_type bm;
    DIunion uu;

    if (b == 0)
        return u;

    uu.ll = u;

    bm = (sizeof(SItype) * BITS_PER_UNIT) - b;
    if (bm <= 0) {
        w.s.high = 0;
        w.s.low = (USItype)uu.s.high >> -bm;
    } else {
        USItype carries = (USItype)uu.s.high << bm;
        w.s.high = (USItype)uu.s.high >> b;
        w.s.low = ((USItype)uu.s.low >> b) | carries;
    }

    return w.ll;
}
