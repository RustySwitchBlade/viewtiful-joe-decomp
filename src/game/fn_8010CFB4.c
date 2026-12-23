#include "game.h"

s32 fn_800E348C(s32, s32, s32, s32, s32);
void fn_800E36CC(s32);
void fn_800FE634(s32, s32);
s32 fn_80129D10(s32, s32);

void fn_8010CFB4(void *arg0) {
    f32 temp_f31;
    u8 temp_r29;

    temp_r29 = (*(u8 *)((u8 *)arg0 + 0x92));
    switch ((s32) temp_r29) {
    case 0:
        fn_800E348C(arg0, 0x48, 0, 1, 2);
        fn_80129D10(0, 0x17);
        temp_f31 = 0.0f;
        (*(u16 *)((u8 *)arg0 + 0x10D2)) = (s16) temp_r29;
        (*(u16 *)((u8 *)arg0 + 0x10D4)) = (s16) temp_r29;
        (*(f32 *)((u8 *)arg0 + 0x10D8)) = temp_f31;
        fn_800FE634(arg0, 0);
        (*(u16 *)((u8 *)arg0 + 0x28F6)) = 1;
        (*(u8 *)((u8 *)arg0 + 0x796)) = 0;
        (*(u8 *)((u8 *)arg0 + 0x830)) = 0;
        (*(f32 *)((u8 *)arg0 + 0x7EC)) = temp_f31;
        (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);

    case 1:
        fn_800E36CC(arg0);
        return;
    }
}
