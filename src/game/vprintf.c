/* newlib libc/stdio/vprintf.c (newlib 1.9/1.10): vprintf. */
/* Part of newlib, whose stdio comes from Berkeley's. Its licences: LICENSES/newlib.txt, section (1). */
#include "newlib_stdio.h"

typedef char *va_list;
extern int vfprintf(FILE *, const char *, va_list); /* vfprintf */
#define stdout (_impure_ptr->_stdout)

int vprintf(const char *fmt, va_list ap) {
    return vfprintf(stdout, fmt, ap);
}
