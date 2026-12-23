/* vfprintf (newlib libc/stdio as shipped with ProDG): scans the format for a floating-point
 * conversion (%e %f %g %E %G, or an L modifier) after skipping flag/width characters, and
 * dispatches to _vfprintf_r only when one is present, else to the integer-only _vfiprintf_r.
 * _vfiprintf_r is not declared in stdio.h, so its call is unprototyped (crclr cr1eq). */
/* Part of newlib, whose stdio comes from Berkeley's. Its licences: LICENSES/newlib.txt, section (1). */
#include "newlib_stdio.h"

typedef char *va_list;

extern int _vfprintf_r(struct _reent *, FILE *, const char *, va_list);
int _vfiprintf_r();

int vfprintf(FILE *fp, const char *fmt0, va_list ap) {
    const char *fmt = fmt0;

    if (*fmt != 0) {
        do {
            if (*fmt == '%' && fmt[1] != 0) {
                fmt++;
                while (*fmt <= '@' && fmt[1] != 0)
                    fmt++;
                switch (*fmt) {
                case 'L':
                case 'E':
                case 'G':
                case 'e':
                case 'f':
                case 'g':
                    return _vfprintf_r(fp->_data, fp, fmt0, ap);
                }
            }
            fmt++;
        } while (*fmt != 0);
    }
    return _vfiprintf_r(fp->_data, fp, fmt0, ap);
}
