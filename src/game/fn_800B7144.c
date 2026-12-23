#include "game.h"

void PSMTXIdentity(void *);
void fn_800A0A24(s32, s32);
void fn_800DD4C4(s32);
void fn_8019C5C0(s32);
extern u8 lbl_8021E7E4[];

void fn_800B7144(void *arg0) {
    s32 temp_r0_2;
    u16 temp_r0;

    temp_r0 = lbl_803381B0->value52430;
    if ((s32) temp_r0 == 0) {
        (*(u8 *)((u8 *)arg0 + 0x15B)) = (s8) temp_r0;
    }
    ((void (**)(void *))lbl_8021E7E4)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
    PSMTXIdentity(arg0 + 0x220);
    (*(f32 *)((u8 *)arg0 + 0x22C)) = (f32) (*(f32 *)((u8 *)arg0 + 0xC));
    (*(f32 *)((u8 *)arg0 + 0x23C)) = (f32) (*(f32 *)((u8 *)arg0 + 0x1C));
    (*(f32 *)((u8 *)arg0 + 0x24C)) = (f32) (*(f32 *)((u8 *)arg0 + 0x2C));
    if ((s32) (*(s32 *)((u8 *)arg0 + 0x7A8)) < 0) {
        fn_8019C5C0(arg0);
        return;
    }
    fn_800DD4C4(arg0);
    temp_r0_2 = (*(s32 *)((u8 *)arg0 + 0xA14));
    if (temp_r0_2 >= 0) {
        if (temp_r0_2 & 0x40000000) {
            fn_800A0A24(arg0, 1);
            return;
        }
        fn_800A0A24(arg0, 2);
    }
}
