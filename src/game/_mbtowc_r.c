/* Assembly-led reconstruction of the ProDG newlib multibyte converter.
 * Locale pointer is at reent+0x34; JIS tables remain external for now. */
/* Part of newlib. Its licences: LICENSES/newlib.txt. */
#include "newlib_stdio.h"
typedef unsigned int size_t;
typedef int wchar_t;
extern size_t strlen(const char *);
extern int strcmp(const char *, const char *);
struct LocaleReent { char prefix[0x34]; char *locale; };
enum JisAction { COPY_A, COPY_J, COPY_J2, MARK_A, MARK_J, CONTINUE, EMPTY, ERROR };
extern enum JisAction lbl_8024B4C4[12][9];
extern int lbl_8024B314[12][9];
#define LOCALE (((struct LocaleReent *)data)->locale)
int _mbtowc_r(struct _reent *data, wchar_t *pwc, const char *s, size_t n, int *state)
{
    wchar_t dummy;
    unsigned char *t = (unsigned char *)s;
    if (pwc == 0) pwc = &dummy;
    if (s != 0 && n == 0) return -1;
    if (LOCALE != 0 && strlen(LOCALE) > 1) {
        if (!strcmp(LOCALE, "C-SJIS")) {
            int ch = *t;
            if (s == 0) return 0;
            if ((ch >= 0x81 && ch <= 0x9f) || (ch >= 0xe0 && ch <= 0xef)) {
                int ch2 = t[1];
                if (n <= 1) return -1;
                if ((ch2 >= 0x40 && ch2 <= 0x7e) || (ch2 >= 0x80 && ch2 <= 0xfc)) {
                    *pwc = (ch << 8) + ch2;
                    return 2;
                }
                return -1;
            }
        } else if (!strcmp(LOCALE, "C-EUCJP")) {
            int ch = *t;
            if (s == 0) return 0;
            if (ch >= 0xa1 && ch <= 0xfe) {
                int ch2 = t[1];
                if (n <= 1) return -1;
                if (ch2 >= 0xa1 && ch2 <= 0xfe) {
                    *pwc = (ch << 8) + ch2;
                    return 2;
                }
                return -1;
            }
        } else if (!strcmp(LOCALE, "C-JIS")) {
            int curr_state;
            size_t i;
            unsigned char *ptr;
            if (s == 0) { *state = 0; return 1; }
            curr_state = *state ? 3 : 0;
            ptr = t;
            for (i = 0; i < n; i++) {
                int category;
                enum JisAction action;
                int ch = t[i];
                switch (ch) {
                case 0x1b: category = 0; break;
                case '$': category = 1; break;
                case '@': category = 3; break;
                case '(': category = 2; break;
                case 'B': category = 4; break;
                case 'J': category = 5; break;
                case 0: category = 6; break;
                default: category = ch >= 0x21 && ch <= 0x7e ? 7 : 8; break;
                }
                action = lbl_8024B4C4[curr_state][category];
                curr_state = lbl_8024B314[curr_state][category];
                switch (action) {
                case EMPTY: *state = 0; *pwc = 0; return i;
                case COPY_A: *state = 0; *pwc = *ptr; return i + 1;
                case COPY_J: *state = 0; *pwc = (ptr[0] << 8) + ptr[1]; return i + 1;
                case COPY_J2: *state = 1; *pwc = (ptr[0] << 8) + ptr[1]; return ptr - t + 2;
                case MARK_A: case MARK_J: ptr = t + i + 1; break;
                case CONTINUE: break;
                case ERROR: default: return -1;
                }
            }
            return -1;
        }
    }
    if (s == 0) return 0;
    *pwc = *t;
    if (*t == 0) return 0;
    return 1;
}
