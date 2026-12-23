/* SN Systems ProDG runtime: write(fd, buf, n).  fds 1 and 2 go to the console helper
 * fn_801F5554; fd 0 fails; anything else goes to the libsn file layer (fn_801B26C8). */
extern int fn_801F5554(const void *, int);
extern int fn_801B26C8(int, const void *, int);

int fn_801F55B0(int fd, const void *buf, int n) {
    if ((unsigned int)(fd - 1) <= 1)
        return fn_801F5554(buf, n);
    if (fd == 0)
        return -1;
    return fn_801B26C8(fd, buf, n);
}
