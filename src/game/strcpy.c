/* newlib libc/string/strcpy.c (newlib 1.9/1.10, same text through 1.11): strcpy, word-at-a-time copy on aligned input. */
/* Part of newlib. Its licences: LICENSES/newlib.txt. */

/* Nonzero if either X or Y is not aligned on a "long" boundary.  */
#define UNALIGNED(X, Y) (((long)X & (sizeof(long) - 1)) | ((long)Y & (sizeof(long) - 1)))

/* Nonzero if X (a long int) contains a NULL byte. */
#define DETECTNULL(X) (((X)-0x01010101) & ~(X)&0x80808080)

char *strcpy(char *dst0, const char *src0) {
    char *dst = dst0;
    const char *src = src0;
    long *aligned_dst;
    const long *aligned_src;

    /* If SRC or DEST is unaligned, then copy bytes.  */
    if (!UNALIGNED(src, dst)) {
        aligned_dst = (long *)dst;
        aligned_src = (long *)src;

        /* SRC and DEST are both "long int" aligned, try to do "long int"
           sized copies.  */
        while (!DETECTNULL(*aligned_src)) {
            *aligned_dst++ = *aligned_src++;
        }

        dst = (char *)aligned_dst;
        src = (char *)aligned_src;
    }

    while (*dst++ = *src++)
        ;
    return dst0;
}
