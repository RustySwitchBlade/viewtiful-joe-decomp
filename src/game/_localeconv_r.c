/* newlib libc/locale/localeconv.c (newlib 1.9/1.10): _localeconv_r.  The "C" lconv table is
 * lbl_8020E2B4 (12 string pointers, 0x30 bytes, .rodata). */
/* Part of newlib. Its licences: LICENSES/newlib.txt. */
struct lconv {
    char *decimal_point;
    char *thousands_sep;
    char *grouping;
    char *int_curr_symbol;
    char *currency_symbol;
    char *mon_decimal_point;
    char *mon_thousands_sep;
    char *mon_grouping;
    char *positive_sign;
    char *negative_sign;
    char int_frac_digits;
    char frac_digits;
    char p_cs_precedes;
    char p_sep_by_space;
    char n_cs_precedes;
    char n_sep_by_space;
    char p_sign_posn;
    char n_sign_posn;
};
struct _reent;
extern const struct lconv lbl_8020E2B4;

struct lconv *_localeconv_r(struct _reent *data) {
    return (struct lconv *)&lbl_8020E2B4;
}
