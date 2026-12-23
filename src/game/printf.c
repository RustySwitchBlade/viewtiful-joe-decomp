/* newlib libc/stdio/printf.c (newlib 1.9/1.10): printf. */
/* Part of newlib, whose stdio comes from Berkeley's. Its licences: LICENSES/newlib.txt, section (1). */
#include "newlib_stdio.h"
#include "newlib_stdarg.h"

extern int vfprintf(FILE *, const char *, va_list); /* vfprintf */

int printf(const char *fmt, ...) {
    int ret;
    va_list ap;

    va_start(ap, fmt);
    _stdout_r(_REENT)->_data = _REENT;
    ret = vfprintf(_stdout_r(_REENT), fmt, ap);
    va_end(ap);
    return ret;
}
