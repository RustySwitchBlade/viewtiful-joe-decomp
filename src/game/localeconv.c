/* newlib libc/locale/localeconv.c (newlib 1.9/1.10): localeconv = _localeconv_r(_REENT). */
/* Part of newlib. Its licences: LICENSES/newlib.txt. */
struct _reent;
struct lconv;
extern struct lconv *_localeconv_r(struct _reent *); /* _localeconv_r */
extern struct _reent *lbl_80337D64;               /* _impure_ptr */

struct lconv *localeconv(void) {
    return _localeconv_r(lbl_80337D64);
}
