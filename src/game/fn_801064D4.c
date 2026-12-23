#include "game.h"

void fn_800FE8C0(s32, s32, s32);
void fn_800FF638(s32, s32);
s32 fn_800FFF8C(s32, s32, s32);
void fn_80101DDC(s32);
extern f32 lbl_802033E0[];
extern f32 lbl_802033E4[];
typedef struct { u8 pad[0x14]; s32 held; s32 pressed; } Pad940;
extern Pad940 lbl_8026E940[];
extern s32 lbl_8026E954[];

void fn_801064D4(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    f32 var_f0;
    s32 temp_r8;
    s32 var_r10;

    temp_r8 = lbl_8026E954[0] & 0x10001;
    if (temp_r8 != 0) {
        var_f0 = lbl_802033E0[0];
        goto block_4;
    }
    var_r10 = arg7;
    var_r10 = lbl_8026E954[0] & 0x20002;
    if (var_r10 != 0) {
        var_f0 = lbl_802033E4[0];
block_4:
        (*(f32 *)((u8 *)arg0 + 0x2EC)) = var_f0;
    }
    if (((u8) (*(u8 *)((u8 *)arg0 + 0x92)) <= 2U) && (fn_800FFF8C(arg0, arg1, arg2) == 0)) {
        if (!(lbl_8026E940[0].held & 0x400) || !(lbl_803381B0->flagsAA4 & 0x01000000)) {
            (*(u8 *)((u8 *)arg0 + 0x92)) = 3U;
            return;
        }
        if ((lbl_8026E940[0].pressed & 0x100) && !((*(s32 *)((u8 *)lbl_803381B0 + 0xA88)) & 0x40000000)) {
            if ((s32) (*(u8 *)((u8 *)arg0 + 0x7E7)) == 0) {
                if ((lbl_8026E940[0].held & 0x0C040004) &&
                    ((s32) ((*(s32 *)((u8 *)arg0 + 0x2FC)) & 0xFF000000) == 0x7F000000)) {
                    (*(f32 *)((u8 *)arg0 + 0x2D4)) = (f32) lbl_802033E4[0];
                    fn_800FE8C0(arg0, 1, 0xC);
                    return;
                }
                fn_800FF638(arg0, 0);
                return;
            }
            if ((((s32) (*(u8 *)((u8 *)arg0 + 0x10E4)) != 0) || ((s32) lbl_803381B0->resetArea[0x80] == 8)) && (!((*(s32 *)((u8 *)arg0 + 0x7E8)) & 0x200) || ((s32) lbl_803381B0->resetArea[0x80] == 7))) {
                fn_800FF638(arg0, 1);
                return;
            }
            goto block_22;
        }
block_22:
        if ((s32) (*(u8 *)((u8 *)arg0 + 0x7E7)) == 0) {
            if ((lbl_8026E954[0] & 0x0C040004) && ((s32) (*(u8 *)((u8 *)arg0 + 0x796)) != 0)) {
                fn_800FE8C0(arg0, 1, 5);
                return;
            }
            if ((lbl_8026E954[0] & 0x03080008) && ((s32) (*(u8 *)((u8 *)arg0 + 0x796)) != 0)) {
                fn_80101DDC(arg0);
            }
        }
    }
}
