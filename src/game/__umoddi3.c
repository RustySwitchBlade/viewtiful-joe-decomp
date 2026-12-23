/* GCC 2.95.3 libgcc2.c (L_umoddi3): __umoddi3.  See include/libgcc2_di.h. */
/* Part of GNU CC. Copyright (C) 1989, 92-97, 1998 Free Software Foundation, Inc.
 * GNU General Public License, version 2 or later, with an exception for programs linked with this library:
 * LICENSES/libgcc.txt, LICENSES/GPL-2.0.txt. */
#define LIBGCC2_NEED_UDIVMODDI4
/* each libgcc object has its own local __clz_tab; distinct names keep symbols.txt unambiguous */
#define __clz_tab __clz_tab_umoddi3
#include "libgcc2_di.h"

UDItype __umoddi3(UDItype u, UDItype v) {
    UDItype w;

    (void)__udivmoddi4(u, v, &w);

    return w;
}
