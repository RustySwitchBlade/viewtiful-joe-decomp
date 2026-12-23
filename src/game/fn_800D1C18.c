#include "game.h"

void PSVECAdd(s32, s32, s32);
s32 fn_800C4C4C(s32);
void fn_800FE1A8(s32);

void fn_800D1C18(void *arg0) {
    GameEntity *player = &lbl_802C6280;
    register f32 temp_f12 asm("fr12");
    register s32 temp_r3 asm("r3");
    register void *temp_r29 asm("r29");

    temp_r3 = arg0 + 0x74;
    PSVECAdd(temp_r3, arg0 + 0x80, temp_r3);
    temp_r29 = arg0 + 0x114;
    __asm__ volatile("" ::: "memory");
    (*(f32 *)((u8 *)arg0 + 0x40)) = (f32) ((*(f32 *)((u8 *)temp_r29 + 0x4)) + (f32) (f64) (s8) (*(u8 *)(((u8 *)player) + 0x2900)));
    temp_f12 = (*(f32 *)((u8 *)temp_r29 + 0x8));
    (*(f32 *)((u8 *)arg0 + 0x44)) = temp_f12;
    (*(f32 *)((u8 *)arg0 + 0x44)) = (f32) (temp_f12 + (f32) (f64) (s8) (*(u8 *)(((u8 *)player) + 0x2901)));
    if ((s32) (*(u8 *)((u8 *)temp_r29 + 0x11)) != 0) {
        fn_800FE1A8(arg0);
    }
    if (fn_800C4C4C(arg0) == 1) {
        (*(s32 *)((u8 *)arg0 + 0xD0)) = (s32) ((*(s32 *)((u8 *)arg0 + 0xD0)) | 1);
    }
    __asm__ volatile("" ::: "memory");
}
