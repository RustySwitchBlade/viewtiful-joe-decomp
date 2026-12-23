/* GCC 2.95 libgcc2.c (L_ctors): __do_global_ctors, with gbl-ctors.h's default DO_GLOBAL_CTORS_BODY.
 * lbl_801F6B60 is __CTOR_LIST__ (the word after the end of .text). ON_EXIT is empty for this target. */
/* Part of GNU CC. Copyright (C) 1989, 92-97, 1998 Free Software Foundation, Inc.
 * GNU General Public License, version 2 or later, with an exception for programs linked with this library:
 * LICENSES/libgcc.txt, LICENSES/GPL-2.0.txt. */

typedef void (*func_ptr)(void);
extern func_ptr lbl_801F6B60[]; /* __CTOR_LIST__ */
#define __CTOR_LIST__ lbl_801F6B60

#define DO_GLOBAL_CTORS_BODY                                        \
    do {                                                            \
        unsigned long nptrs = (unsigned long)__CTOR_LIST__[0];      \
        unsigned i;                                                 \
        if (nptrs == (unsigned long)-1)                             \
            for (nptrs = 0; __CTOR_LIST__[nptrs + 1] != 0; nptrs++) \
                ;                                                   \
        for (i = nptrs; i >= 1; i--)                                \
            __CTOR_LIST__[i]();                                     \
    } while (0)

void __do_global_ctors(void) {
    DO_GLOBAL_CTORS_BODY;
}
