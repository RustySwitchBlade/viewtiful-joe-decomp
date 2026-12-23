#include "game.h"

void *fn_8009F0F8(s32, s32, s32);
void fn_8009F5E4(s32);
void fn_800A016C(s32);
s32 fn_80117DDC(s32);

void *fn_8009F350(void *arg0) {
    void *temp_r3;

    temp_r3 = fn_8009F0F8(arg0, fn_80117DDC((*(s16 *)((u8 *)arg0 + 0xA))), (u8 *)lbl_803381B0 + 0xCB0);
    if (temp_r3 != NULL) {
        fn_8009F5E4(temp_r3);
        if ((*(s32 *)((u8 *)temp_r3 + 0x790)) & 0x02012000) {
            fn_800A016C(temp_r3);
        }
    }
    return temp_r3;
}
