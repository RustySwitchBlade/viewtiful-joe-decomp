/* GCC 2.95 <va-ppc.h> (System V / EABI PowerPC) va_list and va_start, for the game's ProDG libc
 * units.  The SN toolchain ships no stdarg.h; this reproduces GCC's own definitions. */
/* va-ppc.h is part of GNU CC: GNU General Public License, version 2 or later, LICENSES/GPL-2.0.txt. */
#ifndef NEWLIB_STDARG_H
#define NEWLIB_STDARG_H

typedef struct __va_list_tag {
    char gpr;                /* index into the array of 8 GPRs stored in the register save area
                                gpr=0 corresponds to r3, gpr=1 to r4, etc. */
    char fpr;                /* index into the array of 8 FPRs stored in the register save area
                                fpr=0 corresponds to f1, fpr=1 to f2, etc. */
    char *overflow_arg_area; /* location on stack that holds the next overflow argument */
    char *reg_save_area;     /* where r3:r10 and f1:f8 (if saved) are stored */
} __va_list[1], __gnuc_va_list[1];

typedef __gnuc_va_list va_list;

/* On SysV/EABI PowerPC, GCC 2.95's __builtin_saveregs() spills r3..r10 (and f1..f8 when cr1.eq
 * says FP args were passed), builds a __va_list_tag block in the frame, and returns its address;
 * va_start copies that block into AP. */
#define __va_start_common(AP, FAKE)                                    \
    __extension__({                                                    \
        (AP)[0] = *(struct __va_list_tag *)__builtin_saveregs();       \
        (void)0;                                                       \
    })

#define va_start(AP, LASTARG) __va_start_common(AP, 0)
#define va_end(AP) ((void)0)

/* va_arg from GCC 2.95's va-ppc.h (System V): doubles come from the FPR save area, long longs
 * from an even GPR pair, other scalars from the GPR save area, aggregates by reference, and
 * anything else from the overflow area. */
#define __va_size(TYPE) ((sizeof(TYPE) + sizeof(long) - 1) / sizeof(long))
#define __va_float_p(TYPE) (__builtin_classify_type(*(TYPE *)0) == 8)
#define __va_longlong_p(TYPE) ((__va_float_p(TYPE) == 0) && (((__alignof__(TYPE) == 8) ? 1 : 0)))
#define __va_aggregate_p(TYPE) (__builtin_classify_type(*(TYPE *)0) >= 12)
#define __va_regsave(AP, R) ((AP)->reg_save_area + (R))
#define __va_gregno(AP) ((AP)->gpr * 4)
#define __va_fregno(AP) (32 + (AP)->fpr * 8)
#define __va_overflow(AP) (AP)->overflow_arg_area

#define va_arg(AP, TYPE)                                                                      \
    __extension__(*({                                                                         \
        register TYPE *__ptr;                                                                 \
                                                                                              \
        if (__va_float_p(TYPE) && (AP)->fpr < 8) {                                            \
            __ptr = (TYPE *)(void *)__va_regsave(AP, __va_fregno(AP));                        \
            (AP)->fpr++;                                                                      \
        }                                                                                     \
                                                                                              \
        else if (!__va_float_p(TYPE) && !__va_aggregate_p(TYPE)                               \
                 && (AP)->gpr + __va_size(TYPE) <= 8) {                                       \
            if (__va_longlong_p(TYPE) && ((AP)->gpr & 1))                                     \
                (AP)->gpr++;                                                                  \
            __ptr = (TYPE *)(void *)__va_regsave(AP, __va_gregno(AP));                        \
            (AP)->gpr += __va_size(TYPE);                                                     \
        }                                                                                     \
                                                                                              \
        else if (!__va_float_p(TYPE) && !__va_aggregate_p(TYPE) && (AP)->gpr < 8) {          \
            /* the registers run out with this argument: the rest come from the stack */      \
            (AP)->gpr = 8;                                                                    \
            __ptr = (TYPE *)(void *)__va_overflow(AP);                                        \
            __va_overflow(AP) += __va_size(TYPE) * sizeof(long);                              \
        }                                                                                     \
                                                                                              \
        else if (__va_aggregate_p(TYPE)) {                                                    \
            __ptr = *(TYPE **)(void *)(__va_overflow(AP));                                    \
            __va_overflow(AP) += sizeof(TYPE *);                                              \
        }                                                                                     \
                                                                                              \
        else {                                                                                \
            __ptr = (TYPE *)(void *)__va_overflow(AP);                                        \
            __va_overflow(AP) += __va_size(TYPE) * sizeof(long);                              \
        }                                                                                     \
        __ptr;                                                                                \
    }))

#endif
