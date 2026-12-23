#include "game.h"
s32 fn_80007B0C(void);
extern u8 *lbl_80338100;
s32 fn_80007A40(void) {
    s32 r;
    *(s32 *)(lbl_80338100 + 8) = 2;
    r = fn_80007B0C();
    if (r != 0) {
        u8 *p = lbl_80338100;
        p[2] = 0;
        p[1] = 0;
    }
    return r;
}
