#include "game.h"

s32 fn_80121F00();

void fn_80121F50(void *arg0) {
    u16 var_r0;

    if (fn_80121F00() == 1) {
        if ((*(u16 *)((u8 *)arg0 + 0x0)) & 0x10) {
            var_r0 = (*(u16 *)((u8 *)arg0 + 0x56));
        } else {
            var_r0 = (*(u16 *)((u8 *)arg0 + 0x4E));
        }
    } else if ((*(u16 *)((u8 *)arg0 + 0x0)) & 0x10) {
        var_r0 = (*(u16 *)((u8 *)arg0 + 0x54));
    } else {
        var_r0 = (*(u16 *)((u8 *)arg0 + 0x4C));
    }
    (*(u16 *)((u8 *)arg0 + 0x58)) = var_r0;
}
