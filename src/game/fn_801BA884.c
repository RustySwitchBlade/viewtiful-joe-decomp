/* SN Systems libc glue: buffered stdout writer behind the ProDG stdio.  Twin of fn_801B9294 (stderr).
 * mode 1 flushes the 128-byte buffer through fn_801F5600; otherwise copies len bytes into it,
 * flushing whenever the count passes the limit.  Names of the globals are unknown. */
extern int fn_801F5600(int, unsigned char *, int);
extern unsigned char lbl_80316CA0[128]; /* buffer */
extern int lbl_80337D44;                /* count */
extern int lbl_80337D48;                /* limit */
extern unsigned char *lbl_80337D4C;     /* write pointer */

int fn_801BA884(int fd, const unsigned char *buf, unsigned int len, int mode) {
    unsigned int i;

    if (mode == 1) {
        int r = fn_801F5600(fd, lbl_80316CA0, lbl_80337D44);
        lbl_80337D44 = 0;
        lbl_80337D4C = lbl_80316CA0;
        return r;
    }
    for (i = 0; i < len; i++) {
        *lbl_80337D4C = buf[i];
        lbl_80337D4C++;
        if (++lbl_80337D44 > lbl_80337D48) {
            int r = fn_801F5600(fd, lbl_80316CA0, lbl_80337D48);
            lbl_80337D4C = lbl_80316CA0;
            lbl_80337D44 = 0;
            if (r == 0)
                return 0;
        }
    }
    return i;
}
