#include "game.h"
s32 fn_8012272C(void);
void fn_80125B94(u8 *e) {
    if (fn_8012272C() == 2) {
        e[0x41] = e[0x40];
    } else {
        e[0x41] = 0x7F;
    }
}
