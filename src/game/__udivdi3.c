/* GCC 2.95.3 libgcc2.c (L_udivdi3): __udivdi3.  See include/libgcc2_di.h. */
/* Part of GNU CC. Copyright (C) 1989, 92-97, 1998 Free Software Foundation, Inc.
 * GNU General Public License, version 2 or later, with an exception for programs linked with this library:
 * LICENSES/libgcc.txt, LICENSES/GPL-2.0.txt. */
#define LIBGCC2_NEED_UDIVMODDI4
/* each libgcc object has its own local __clz_tab; distinct names keep symbols.txt unambiguous */
#define __clz_tab __clz_tab_udivdi3
#include "libgcc2_di.h"

UDItype __udivdi3(UDItype n, UDItype d) {
    return __udivmoddi4(n, d, (UDItype *)0);
}
