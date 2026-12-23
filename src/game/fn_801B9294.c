/* SN Systems libc glue: buffered stdout writer behind the ProDG stdio.  Twin of fn_801BA884.
 * mode 1 flushes the 128-byte buffer through fn_801F5600; otherwise copies len bytes into it,
 * flushing whenever the count passes the limit.  Names of the globals are unknown. */
extern int fn_801F5600(int, unsigned char *, int);
extern unsigned char lbl_80316C20[128]; /* buffer */
extern int lbl_80337D38;                /* count */
extern int lbl_80337D3C;                /* limit */
extern unsigned char *lbl_80337D40;     /* write pointer */

int fn_801B9294(int fd, const unsigned char *buf, unsigned int len, int mode) {
    unsigned int i;

    if (mode == 1) {
        int r = fn_801F5600(fd, lbl_80316C20, lbl_80337D38);
        lbl_80337D38 = 0;
        lbl_80337D40 = lbl_80316C20;
        return r;
    }
    for (i = 0; i < len; i++) {
        *lbl_80337D40 = buf[i];
        lbl_80337D40++;
        if (++lbl_80337D38 > lbl_80337D3C) {
            int r = fn_801F5600(fd, lbl_80316C20, lbl_80337D3C);
            lbl_80337D40 = lbl_80316C20;
            lbl_80337D38 = 0;
            if (r == 0)
                return 0;
        }
    }
    return i;
}
