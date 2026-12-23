/* SN Systems libc glue (used by the ftoa at fn_801B8DBC): round a decimal digit string of n digits up at digit n-1, propagating the carry through 9s. Returns 0 when the carry falls off the front (caller then writes a leading 1). */
int fn_801B8C98(char *buf, int n) {
    if (n > 0) {
        n--;
        if (buf[n] > '4') {
            do {
                buf[n] = '0';
            } while (--n > 0 && buf[n] == '9');
            if (buf[n] == '9')
                return 0;
            buf[n]++;
        }
    }
    return 1;
}
