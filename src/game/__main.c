/* libgcc2.c's __main (GCC calls it at the start of main): runs the global constructors, once. */
/* Part of GNU CC. Copyright (C) 1989, 92-97, 1998 Free Software Foundation, Inc.
 * GNU General Public License, version 2 or later, with an exception for programs linked with this library:
 * LICENSES/libgcc.txt, LICENSES/GPL-2.0.txt. */
#include "types.h"
extern s32 lbl_80316D20[];
void __do_global_ctors(void);

void __main(void) {
    if (lbl_80316D20[0] == 0) {
        lbl_80316D20[0] = 1;
        __do_global_ctors();
    }
}
