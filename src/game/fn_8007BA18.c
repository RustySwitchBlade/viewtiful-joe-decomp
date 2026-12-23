#include "game.h"

void fn_800A28EC(s32, s32);
void fn_800DD4C4(s32);
void fn_800DD9A0(s32, s32);
extern u8 lbl_8021A944[];
extern u8 lbl_8021A97C[];
extern u8 lbl_8021A9B4[];
extern u8 lbl_8021A9EC[];
extern u8 lbl_8021AA24[];

void fn_8007BA18(void *arg0) {
    s32 temp_r9;
    u16 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_3;

    temp_r0 = lbl_803381B0->value52430;
    if ((s32) temp_r0 == 0) {
        (*(u8 *)((u8 *)arg0 + 0x15B)) = (u8) temp_r0;
    }
    temp_r0_2 = (*(u8 *)((u8 *)arg0 + 0x15B));
    if ((s32) temp_r0_2 == 0) {
        ((void (**)(void *))lbl_8021AA24)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
    } else if ((s32) temp_r0_2 == 2) {
        fn_800A28EC(arg0, 0);
    }
    temp_r9 = (*(s32 *)((u8 *)lbl_803381B0 + 0x118));
    if (!(temp_r9 & 0x08000000) && ((u8) (*(u8 *)((u8 *)arg0 + 0x90)) <= 2U) && (temp_r9 >= 0)) {
        temp_r0_3 = (*(u8 *)((u8 *)arg0 + 0x94));
        switch ((s32) temp_r0_3) {
        case 0x48:
            fn_800DD9A0(arg0, lbl_8021A944);
            fn_800DD9A0(arg0, lbl_8021A9EC);
            break;
        case 0x49:
            fn_800DD9A0(arg0, lbl_8021A97C);
            fn_800DD9A0(arg0, lbl_8021A9B4);
            break;
        }
    }
    fn_800DD4C4(arg0);
}
