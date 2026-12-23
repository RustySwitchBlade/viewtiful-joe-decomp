#include "game.h"

void fn_800FE8C0(s32, s32, s32);

void fn_8006A41C(void *arg0) {
    GameEntity *player = &lbl_802C6280;
    s32 var_r0;

    if (((s32) (*(u8 *)((u8 *)arg0 + 0x91)) == 1) && ((s32) player->pad10E2[2] == 1)) {
        (*(f32 *)((u8 *)arg0 + 0x7EC)) = (f32) 15.0f;
    }
    if ((s16) (*(s16 *)((u8 *)arg0 + 0xFAC)) < 0) {
        fn_800FE8C0(arg0, 3, 0);
        return;
    }
    var_r0 = 1;
    if (((*(f32 *)((u8 *)arg0 + 0x7B4)) >= (*(f32 *)((u8 *)arg0 + 0x68)))) {
        var_r0 = 0;
    }
    if (var_r0 != 0) {
        if (var_r0 == 1) {
            (*(f32 *)((u8 *)arg0 + 0x270)) = (f32) -4.5f;
        }
    } else {
        (*(f32 *)((u8 *)arg0 + 0x270)) = (f32) 4.5f;
        __asm__ volatile("" ::: "memory");
        (*(f32 *)((u8 *)arg0 + 0xA4)) = (f32) 4.5f;
    }
    fn_800FE8C0(arg0, 1, 1);
}
