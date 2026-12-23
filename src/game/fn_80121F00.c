#include "game.h"

s32 fn_8012272C();

s32 fn_80121F00(void *arg0) {
    s32 var_r3;

    if (fn_8012272C() != 2) {
        return 0;
    }
    var_r3 = 0;
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x8)) != 0) {
        var_r3 = 1;
    }
    return var_r3;
}
