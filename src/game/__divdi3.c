/* GCC 2.95.3 libgcc2.c (L_divdi3): __divdi3.  See include/libgcc2_di.h. */
/* Part of GNU CC. Copyright (C) 1989, 92-97, 1998 Free Software Foundation, Inc.
 * GNU General Public License, version 2 or later, with an exception for programs linked with this library:
 * LICENSES/libgcc.txt, LICENSES/GPL-2.0.txt. */
#define LIBGCC2_NEED_UDIVMODDI4
/* each libgcc object has its own local __clz_tab; distinct names keep symbols.txt unambiguous */
#define __clz_tab __clz_tab_divdi3
#include "libgcc2_di.h"

DItype __divdi3(DItype u, DItype v) {
    word_type c = 0;
    DIunion uu, vv;
    DItype w;

    uu.ll = u;
    vv.ll = v;

    if (uu.s.high < 0)
        c = ~c, uu.ll = __negdi2(uu.ll);
    if (vv.s.high < 0)
        c = ~c, vv.ll = __negdi2(vv.ll);

    w = __udivmoddi4(uu.ll, vv.ll, (UDItype *)0);
    if (c)
        w = __negdi2(w);

    return w;
}
