/* SN Systems libc glue: ftoa(x, ndigits, fmt, strip) -> static string in lbl_80316BA0.
 * fmt is 'f' or an exponent letter ('e'/'E'); strip != 0 removes trailing zeros.
 * Helpers: floor floor, fmod fmod, fn_801B8C98 round digits, fn_801B8D40 ultoa. */
#include "newlib_fdlibm.h"

extern double floor(double);          /* floor */
extern double fmod(double, double);  /* fmod */
extern int fn_801B8C98(char *, int);        /* round a digit string, 0 = carried out */
extern char *fn_801B8D40(int, char *, int); /* ultoa(value, buf, base) */
extern char lbl_80316BA0[128];

char *fn_801B8DBC(double x, int ndig, char fmt, int strip) {
    __int32_t hx;
    char *p;
    int i, exp, nd, total, n, lo, hi, ipos;
    double ip, eps;

    GET_HIGH_WORD(hx, x);
    i = hx & 0xffff0000;
    switch (i) {
    case 0x7ff00000:
        return "Inf";
    case 0xfff00000:
        return "-Inf";
    case 0x7ff80000:
    case 0x7ffc0000:
    case 0xfffc0000:
        return "NaN";
    case 0xfff80000:
        return "Ind";
    }

    nd = ndig;
    i = 0;
    if (x < 0.0) {
        lbl_80316BA0[0] = '-';
        p = lbl_80316BA0 + 1;
        x = -x;
    } else {
        p = lbl_80316BA0;
    }

    if (x >= 1.0) {
        ip = floor(x);
        x -= ip;
        do {
            n = (int)fmod(ip, 10.0);
            p[i++] = n + '0';
            ip -= n;
            ip /= 10.0;
        } while (ip >= 1.0);
        for (lo = 0, hi = i - 1; lo < hi; lo++, hi--) {
            char t = p[lo];
            p[lo] = p[hi];
            p[hi] = t;
        }
    }

    exp = i;
    if (exp == 0) {
        if (fmt != 'f') {
            if (x != 0.0) {
                x *= 10.0;
                if (x < 1.0) {
                    do {
                        x *= 10.0;
                        exp--;
                    } while (x < 1.0 && exp > -0x3fd);
                }
                exp--;
            }
            if (x >= 1.0) {
                nd = ndig + 1;
                x /= 10.0;
            }
        } else {
            p[exp] = '0';
            i = 1;
        }
    }

    if (exp < 0)
        total = nd;
    else if (fmt == 'f')
        total = nd + (exp < 1 ? 1 : exp);
    else
        total = nd + 1;

    nd = total + 1;
    eps = 5.55111512312578270212e-17;
    for (;;) {
        x *= 10.0;
        eps *= 10.0;
        n = (int)x;
        x -= n;
        if (i < total && x >= eps && x <= 1.0 - eps) {
            p[i++] = n + '0';
            continue;
        }
        break;
    }
    if (x >= 0.5)
        n++;
    p[i++] = n + '0';
    while (i <= total)
        p[i++] = '0';

    if (fn_801B8C98(p, nd) == 0) {
        p[0] = '1';
        total = nd;
        exp++;
    }

    if (ndig != 0) {
        if (fmt == 'f') {
            if (exp > 0)
                ipos = exp;
            else
                ipos = 1;
        } else {
            ipos = 1;
        }
        for (i = total; i > ipos; i--)
            p[i] = p[i - 1];
        p[ipos] = '.';
    } else {
        total--;
    }

    if (strip) {
        while (total != 0 && p[total] == '0')
            total--;
        if (p[total] == '.')
            total--;
    }

    if (fmt != 'f') {
        p[++total] = fmt;
        if (exp >= 0) {
            p[++total] = '+';
            if (exp != 0)
                exp--;
            if (exp <= 9)
                p[++total] = '0';
        } else {
            p[++total] = '-';
            if (exp > -10)
                p[++total] = '0';
            exp = -exp;
        }
        total++;
        fn_801B8D40(exp, p + total, 10);
    } else {
        p[total + 1] = 0;
    }
    return lbl_80316BA0;
}
