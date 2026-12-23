#include "game.h"

s32 fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
s32 fn_800F47C8(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32);
void fn_800FE8C0(s32, s32, s32);
extern f32 lbl_8020A508[];
extern f32 lbl_8020A50C[];
extern f32 lbl_8020A510[];
extern f32 lbl_8020A514[];
extern f32 lbl_8020A518[];
extern f32 lbl_8020A51C[];
extern f32 lbl_8020A520[];

void fn_80163784(void *arg0) {
    Game *game;
    game = lbl_803381B0;
    if ((*(s32 *)((u8 *)game + 0x128)) & 0x8000) {
        (*(u8 *)((u8 *)game + 0x57C)) = 0;
        (*(s32 *)((u8 *)game + 0x144)) = (s32) ((*(s32 *)((u8 *)game + 0x144)) | 0x80000000);
    }
    game = lbl_803381B0;
    if ((*(s32 *)((u8 *)game + 0x128)) & 1) {
        (*(u8 *)((u8 *)game + 0x57C)) = 1;
        (*(s32 *)((u8 *)game + 0x144)) = (s32) ((*(s32 *)((u8 *)game + 0x144)) | 0x40000000);
    }
    if ((s32) (*(s32 *)((u8 *)lbl_803381B0 + 0x144)) >= 0) {
        if ((s32) (*(s32 *)((u8 *)arg0 + 0xD8)) == 0) {
            (*(s32 *)((u8 *)arg0 + 0xD8)) = fn_800F47C8(-1, 0x40007, 0xD3, 0, 0xFF, lbl_8020A508[0], lbl_8020A508[0], lbl_8020A50C[0], lbl_8020A510[0], 0x4202, 0);
        }
        if ((s32) (*(s32 *)((u8 *)arg0 + 0xE0)) == 0) {
            (*(s32 *)((u8 *)arg0 + 0xE0)) = fn_800F47C8(-1, 0x40007, 0xD3, 0, 0xFF, lbl_8020A508[0], lbl_8020A514[0], lbl_8020A50C[0], lbl_8020A510[0], 0x202, 0);
        }
        if ((s32) (*(s32 *)((u8 *)arg0 + 0xDC)) == 0) {
            (*(s32 *)((u8 *)arg0 + 0xDC)) = fn_8009F3C4(-1, 0x6B707, 0xB, 1, 0xFF, lbl_8020A508[0], lbl_8020A508[0], lbl_8020A518[0], lbl_8020A51C[0], 0x2202, 0xFF, 0);
        }
        if (((s32) (*(s32 *)((u8 *)arg0 + 0xD8)) != 0) && ((s32) (*(s32 *)((u8 *)arg0 + 0xE0)) != 0) && ((s32) (*(s32 *)((u8 *)arg0 + 0xDC)) != 0)) {
            fn_800FE8C0((*(s32 *)((u8 *)arg0 + 0xDC)), 1, 0xD);
            (*(u8 *)((u8 *)arg0 + 0x90)) = 1;
        }
    } else if ((s32) (*(s32 *)((u8 *)arg0 + 0xD8)) == 0) {
        (*(s32 *)((u8 *)arg0 + 0xD8)) = fn_800F47C8(-1, 0x40007, 0xD3, 0, 0xFF, lbl_8020A508[0], lbl_8020A508[0], lbl_8020A520[0], lbl_8020A510[0], 0x4202, 0);
    }
}
