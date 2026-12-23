#include "game.h"

s32 fn_8012272C(void);

s8 fn_80123F8C(void *arg0) {
    s8 var_r3;

    if (fn_8012272C() == 2) {
        var_r3 = (s8) (*(u8 *)((u8 *)arg0 + 0xF));
        if (var_r3 >= 0) {
            return var_r3;
        }
    }
    return (s8) (*(u8 *)((u8 *)arg0 + 0x4));
}
