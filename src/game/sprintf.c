/* newlib libc/stdio/sprintf.c (newlib 1.9/1.10): sprintf. */
/* Part of newlib, whose stdio comes from Berkeley's. Its licences: LICENSES/newlib.txt, section (1). */
#include "newlib_stdio.h"
#include "newlib_stdarg.h"

extern int vfprintf(FILE *, const char *, va_list); /* vfprintf */

int sprintf(char *str, const char *fmt, ...) {
    int ret;
    va_list ap;
    FILE f;

    f._flags = __SWR | __SSTR;
    f._bf._base = f._p = (unsigned char *)str;
    f._bf._size = f._w = INT_MAX;
    f._data = _REENT;
    va_start(ap, fmt);
    ret = vfprintf(&f, fmt, ap);
    va_end(ap);
    *f._p = 0;
    return (ret);
}
