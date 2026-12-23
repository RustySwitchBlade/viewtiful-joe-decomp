#include "game.h"
s32 fn_801242A0(s32, s32);
s32 fn_8012A32C(s32 index, s32 arg) {
    register u8 *base __asm__("r9") = (u8 *)&lbl_803381B0->pad52432[2];
    register s32 scaled = index * 4;
    register s32 object;
    __asm__ volatile("" : "+r"(base));
    object = *(s32 *)(base + scaled);
    return fn_801242A0(object, arg) == 0;
}
