#include "game.h"

void fn_8009F65C(s32);
void fn_800FE1AC(s32, s32);
void fn_8018A344(s32, s32);

void fn_8012ACF0(void *arg0) {
    GameEntity *player = &lbl_802C6280;
    s32 temp_r9;
    s8 var_r0;

    if (!((*(s32 *)((u8 *)lbl_803381B0 + 0xC8C)) & 0xFFFF0000)) {
        temp_r9 = (*(s32 *)((u8 *)lbl_803381B0 + 0x114)) & 0x40000;
        if (temp_r9 == 0) {
            fn_8018A344(1, 0);
        }
        var_r0 = 2;
    } else {
        (*(u16 *)((u8 *)lbl_803381B0 + 0xE0)) = 0;
        fn_800FE1AC(((u8 *)player), 0);
        fn_8009F65C(0);
        var_r0 = 1;
    }
    (*(u8 *)((u8 *)arg0 + 0x90)) = var_r0;
}
