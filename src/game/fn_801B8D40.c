/* ultoa: signed/unsigned long to string in the given base. Probably SN Systems' own, like the ftoa at fn_801B8DBC, its
 * only caller. */
#include "types.h"

extern const char lbl_8024AFE8[];
char *fn_801B8CF4(char *s);

char *fn_801B8D40(s32 n, char *s, int base) {
    int neg = (u32)n >> 31;
    int i;

    if (neg && base == 10)
        n = -n;
    i = 0;
    do {
        int q = (u32)n / base;
        s[i++] = lbl_8024AFE8[(u32)n - q * base];
        n = q;
    } while (n != 0);
    if (neg)
        s[i++] = '-';
    s[i] = 0;
    return fn_801B8CF4(s);
}
