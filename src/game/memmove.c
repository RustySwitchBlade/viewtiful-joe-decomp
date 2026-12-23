/* newlib libc/string/memmove.c (newlib 1.9/1.10): memmove, backwards byte copy when overlapping,
 * otherwise memcpy's aligned block copy. */
/* Part of newlib. Its licences: LICENSES/newlib.txt. */
#define UNALIGNED(X, Y) (((long)X & (sizeof(long) - 1)) | ((long)Y & (sizeof(long) - 1)))
#define BIGBLOCKSIZE (sizeof(long) << 2)
#define LITTLEBLOCKSIZE (sizeof(long))
#define TOO_SMALL(LEN) ((LEN) < BIGBLOCKSIZE)

void *memmove(void *dst_void, const void *src_void, unsigned int length) {
    char *dst = dst_void;
    const char *src = src_void;
    long *aligned_dst;
    const long *aligned_src;
    int len = length;

    if (src < dst && dst < src + len) {
        /* Destructive overlap...have to copy backwards */
        src += len;
        dst += len;
        while (len--) {
            *--dst = *--src;
        }
    } else {
        /* Use optimizing algorithm for a non-destructive copy to closely
           match memcpy. If the size is small or either SRC or DST is unaligned,
           then punt into the byte copy loop.  This should be rare.  */
        if (!TOO_SMALL(len) && !UNALIGNED(src, dst)) {
            aligned_dst = (long *)dst;
            aligned_src = (long *)src;

            while (len >= BIGBLOCKSIZE) {
                *aligned_dst++ = *aligned_src++;
                *aligned_dst++ = *aligned_src++;
                *aligned_dst++ = *aligned_src++;
                *aligned_dst++ = *aligned_src++;
                len -= BIGBLOCKSIZE;
            }

            while (len >= LITTLEBLOCKSIZE) {
                *aligned_dst++ = *aligned_src++;
                len -= LITTLEBLOCKSIZE;
            }

            dst = (char *)aligned_dst;
            src = (char *)aligned_src;
        }

        while (len--) {
            *dst++ = *src++;
        }
    }

    return dst_void;
}
