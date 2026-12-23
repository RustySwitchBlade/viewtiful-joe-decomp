#include "game.h"

void fn_800A28EC(s32, s32);
void fn_800DD4C4(s32);
void fn_800DD9A0(s32, s32);
void fn_8019C5C0(s32);
void fn_8019C7CC(s32);
extern u8 lbl_80219E04[];
extern u8 lbl_80219E3C[];
extern u8 lbl_80219E74[];
extern u8 lbl_80219EE4[];

void fn_80074ACC(void *arg0) {
    GameEntity *player = &lbl_802C6280;
    u16 temp_r0;
    u8 temp_r0_2;
    u32 temp_r0_3;

    temp_r0 = lbl_803381B0->value52430;
    if ((s32) temp_r0 == 0) {
        (*(u8 *)((u8 *)arg0 + 0x15B)) = (u8) temp_r0;
    }
    temp_r0_2 = (*(u8 *)((u8 *)arg0 + 0x15B));
    if ((s32) temp_r0_2 == 0) {
        ((void (**)(void *))lbl_80219EE4)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
    } else if ((s32) temp_r0_2 == 2) {
        fn_800A28EC(arg0, 0);
    }
    if (!((*(s32 *)((u8 *)arg0 + 0x7A8)) & 0x10) && ((u8) (*(u8 *)((u8 *)arg0 + 0x90)) <= 1U)) {
        switch (*(u8 *)((u8 *)arg0 + 0x94)) {
        case 0x33:
        case 0x34:
        case 0x56:
            if (player->kind90 == 1 && (u32) (player->state91 - 0xD) <= 1U) {
                fn_800DD9A0(arg0, lbl_80219E04);
                fn_800DD9A0(arg0, lbl_80219E3C);
                fn_800DD9A0(arg0, lbl_80219E74);
            }
            break;
        }
    }
    if ((s32) (*(s32 *)((u8 *)arg0 + 0x7A8)) < 0) {
        fn_8019C7CC((*(s32 *)((u8 *)arg0 + 0x1060)));
        fn_8019C5C0(arg0);
        return;
    }
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) | 0x40000000);
    fn_800DD4C4(arg0);
}
