#include "game.h"

void fn_800FE8C0(s32, s32, s32);
void fn_800FF638(s32, s32);
s32 fn_800FFF8C(s32);
s32 fn_80100D68(s32);
s32 fn_80105D04(s32);
s32 fn_8010AF28(s32);
extern f32 lbl_80203328[];
extern f32 lbl_8020332C[];
extern f32 lbl_80203330[];
extern u8 lbl_8026E940[];
extern s32 lbl_8026E954[];
extern s32 lbl_8026E958[];

void fn_80105108(void *arg0) {
    u8 *e = arg0;
    f32 v;
    u8 st;

    if (*(s32 *)((u8 *)lbl_803381B0 + 0xAA4) & 0x800000) {
        fn_800FE8C0(arg0, 1, 0x14);
        return;
    }
    st = e[0x92];
    if (st == 3 || st == 1) {
        if (fn_800FFF8C(arg0) == 0 && fn_80100D68(arg0) == 0 && (lbl_8026E958[0] & 0x100) && !(*(s32 *)((u8 *)lbl_803381B0 + 0xA88) & 0x40000000)) {
            if (!(e[0x7E7] != 0)) {
                fn_800FF638(arg0, 0);
                return;
            } else {
                if ((e[0x10E4] != 0 || *(u8 *)((u8 *)lbl_803381B0 + 0x160) == 8) && (!(*(s32 *)(e + 0x7E8) & 0x200) || *(u8 *)((u8 *)lbl_803381B0 + 0x160) == 7)) {
                    fn_800FF638(arg0, 1);
                }
            }
        }
    } else if (st > 5U) {
        if (lbl_8026E954[0] & 0x10001) {
            v = lbl_80203328[0];
        } else if (lbl_8026E954[0] & 0x20002) {
            v = lbl_8020332C[0];
        } else {
            goto skip;
        }
        *(f32 *)(e + 0x2EC) = v;
    skip:
        if (*(f32 *)(e + 0x64) > *(f32 *)(e + 0x2D4) + lbl_80203330[0] && e[0x7E7] == 0) {
            fn_800FE8C0(arg0, 1, 0xF);
            return;
        }
        if ((s32) *(s32 *)((u8 *)lbl_803381B0 + 0xA88) < 0) {
            fn_800FE8C0(arg0, 1, 5);
            return;
        }
        if (fn_800FFF8C(arg0) == 0 && fn_80100D68(arg0) == 0 && fn_80105D04(arg0) == 0 && fn_8010AF28(arg0) == 0) {
            u8 *g = lbl_8026E940;
            s32 word = *(s32 *)(g + 0x14);
            if (word & 0x30003) {
                fn_800FE8C0(arg0, 1, 1);
                return;
            } else {
                if (*(s32 *)(g + 0x18) & 0x100 && !(*(s32 *)((u8 *)lbl_803381B0 + 0xA88) & 0x40000000)) {
                    if (e[0x7E7] == 0) {
                        if ((word & 0x0C040004) && ((s32) (*(s32 *)(e + 0x2FC) & 0xFF000000) == 0x7F000000)) {
                            *(f32 *)(e + 0x2D4) = lbl_8020332C[0];
                            fn_800FE8C0(arg0, 1, 0xC);
                            return;
                        }
                        fn_800FF638(arg0, 0);
                        return;
                    }
                    if ((e[0x10E4] != 0 || *(u8 *)((u8 *)lbl_803381B0 + 0x160) == 8) && (!(*(s32 *)(e + 0x7E8) & 0x200) || *(u8 *)((u8 *)lbl_803381B0 + 0x160) == 7)) {
                        fn_800FF638(arg0, 1);
                    }
                }
            }
        }
    }
}
