/* newlib libc/ctype/tolower.c: tolower. */
/* Part of newlib. Its licences: LICENSES/newlib.txt. */
#define _U 01

extern const char lbl_8020E38D[]; /* _ctype_ + 1 */
#define _ctype_ (lbl_8020E38D - 1)

#define isupper(c) ((_ctype_ + 1)[c] & _U)

int tolower(int c) {
    return isupper(c) ? (c) - 'A' + 'a' : c;
}
