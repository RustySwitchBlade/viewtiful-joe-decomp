#include "game.h"

void fn_800A3E34(s32, s32, s32, s32, s32, s32);
void fn_800DDA94(s32, s32, s32);
s32 fn_8019CB30(void);
extern u8 lbl_8021C4A8[];

void fn_80095010(void *arg0) {
    void *temp_r29;

    temp_r29 = (*(s32 *)((u8 *)arg0 + 0x78C));
    fn_800A3E34(arg0, 0x7530, 1, 0, 0, 0);
    fn_800DDA94(arg0, lbl_8021C4A8, 1);
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFFEFFF);
    (*(f32 *)((u8 *)arg0 + 0x9D4)) = (f32) 0.0f;
    (*(f32 *)((u8 *)arg0 + 0x9D8)) = (f32) 0.0f;
    (*(f32 *)((u8 *)arg0 + 0x9DC)) = (f32) -1.0f;
    (*(u16 *)((u8 *)arg0 + 0x9B4)) = 0;
    (*(s32 *)((u8 *)temp_r29 + 0x0)) = fn_8019CB30();
    (*(s32 *)((u8 *)temp_r29 + 0x4)) = fn_8019CB30();
    (*(u8 *)((u8 *)arg0 + 0x90)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x90)) + 1);
}
