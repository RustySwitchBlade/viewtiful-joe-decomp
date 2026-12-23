/* The limit and the offset of the conversion below: 2^31. */
static const double two31 = 2147483648.0;

/* Converts a double to an unsigned 32-bit integer, truncating toward zero: values of 2^31
 * and above are converted after subtracting 2^31 and get the top bit back.
 * This is what the compiler makes of `return (unsigned int)value;`, written out. */
unsigned int __cvt_fp2unsigned(double value) {
    const double *limit = &two31;

    /* Matching aid: an empty barrier that keeps the constant's address in a register, so the
     * load stays `lis; addi; lfd 0(r)`. With this compiler the plain cast folds the low half of
     * the address into the load (`lis; lfd lo(r)`) and is one instruction short. */
    __asm__("" : "+r"(limit));
    if (value >= *limit) return (int)(value - *limit) ^ 0x80000000;
    return (int)value;
}
