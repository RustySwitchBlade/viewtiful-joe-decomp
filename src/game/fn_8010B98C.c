#include "game.h"

s32 fn_800E348C(s32, s32, s32, s32, s32);
s32 fn_800E36CC(s32);
void fn_800FE8C0(s32, s32, s32);
void fn_800FE8D8(s32, s32, s32, s32, s32);
void fn_8010F73C(s32, s32, s32);

void fn_8010B98C(void *arg0) {
    u8 temp_r30;

    temp_r30 = (*(u8 *)((u8 *)arg0 + 0x92));
    switch ((s32) temp_r30) {
    case 0:
        fn_800E348C(arg0, 0x74, 0, 0x10, 2);
        (*(u16 *)((u8 *)arg0 + 0x10D2)) = (s16) temp_r30;
        (*(u16 *)((u8 *)arg0 + 0x10D4)) = (s16) temp_r30;
        (*(f32 *)((u8 *)arg0 + 0x10D8)) = (f32) 0.0f;
        (*(u8 *)((u8 *)arg0 + 0x796)) = 0;
        fn_8010F73C(arg0, 0xB, 8);
        (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);

    case 1:
        if (fn_800E36CC(arg0) != 0) {
            fn_8010F73C(arg0, 0xA, 7);
            if ((*(f32 *)((u8 *)arg0 + 0x64)) > ((*(f32 *)((u8 *)arg0 + 0x2D4)) + 20.0f)) {
                if ((s32) (*(u8 *)((u8 *)arg0 + 0x7E7)) == 0) {
                    fn_800FE8C0(arg0, 1, 0xF);
                    return;
                }
                goto block_9;
            }
            if ((s32) (*(u8 *)((u8 *)arg0 + 0x7E7)) != 0) {
block_9:
                fn_800FE8D8(arg0, 1, 0xF, 0, 1);
                return;
            }
            fn_800FE8C0(arg0, 1, 0);
        } else {
            return;
        }
        break;
    }
}
