/* newlib libc/string/strlen.c (newlib 1.9/1.10): word-at-a-time scan on aligned input. */
/* Part of newlib. Its licences: LICENSES/newlib.txt. */

#define UNALIGNED(X) ((long)X & (sizeof(long) - 1))
#define DETECTNULL(X) (((X)-0x01010101) & ~(X)&0x80808080)

unsigned int strlen(const char *str) {
    const char *start = str;
    unsigned long *aligned_addr;

    if (!UNALIGNED(str)) {
        aligned_addr = (unsigned long *)str;
        while (!DETECTNULL(*aligned_addr))
            aligned_addr++;
        str = (const char *)aligned_addr;
    }

    while (*str)
        str++;
    return str - start;
}
