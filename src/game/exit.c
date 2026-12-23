/* exit of newlib's libc (0x801B7FBC): calls the functions registered with atexit, newest first, then the stdio
   cleanup function if one is set, then _exit. Adapted from newlib 1.10's libc/stdlib/exit.c. */
/* Part of newlib. Its licences: LICENSES/newlib.txt. */

struct _atexit {
    struct _atexit *_next;
    int _ind;
    void (*_fns[32])(void);
};

/* The two fields of struct _reent that exit uses, at the offsets the code shows. */
struct exit_reent {
    char unk0[0x3C];
    void (*__cleanup)(struct exit_reent *);
    char unk40[0x148 - 0x40];
    struct _atexit *_atexit;
};

extern struct exit_reent *lbl_80337D64; /* _impure_ptr */
#define _REENT lbl_80337D64

void _exit(int code) __attribute__((noreturn));

void exit(int code) {
    register struct _atexit *p;
    register int n;

    for (p = _REENT->_atexit; p; p = p->_next)
        for (n = p->_ind; --n >= 0;)
            (*p->_fns[n])();
    if (_REENT->__cleanup)
        (*_REENT->__cleanup)(_REENT);
    _exit(code);
}
