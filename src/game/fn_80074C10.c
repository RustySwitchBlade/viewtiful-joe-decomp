#include "game.h"

void fn_80074CE0(s32);
void *fn_800F47C8(f32, s32, s32, s32, s32, s32, f32, f32, f32, s32, u8);

void fn_80074C10(void *arg0) {
    void *temp_r3;

    (*(u16 *)((u8 *)arg0 + 0xFAC)) = 0x4E20;
    (*(f32 *)((u8 *)arg0 + 0x2E8)) = (f32) 10000.0f;
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) (((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFFF8FF) | 0x100000);
    fn_80074CE0(arg0);
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) | 0x10000);
    if ((u32) ((*(u8 *)((u8 *)arg0 + 0x94)) - 0x33) <= 1U) {
        temp_r3 = fn_800F47C8(0.0f, -1, 0x40007, 0xC7, 0, (*(s32 *)((u8 *)arg0 + 0x2D0)), (*(f32 *)((u8 *)arg0 + 0x60)), (*(f32 *)((u8 *)arg0 + 0x64)), (*(f32 *)((u8 *)arg0 + 0x68)), (*(s32 *)((u8 *)arg0 + 0x790)), (*(u8 *)((u8 *)arg0 + 0x794)));
        if (temp_r3 != NULL) {
            (*(u8 *)((u8 *)temp_r3 + 0x277)) = 0x60;
            (*(s32 *)((u8 *)temp_r3 + 0x8C)) = (s32) ((*(s32 *)((u8 *)temp_r3 + 0x8C)) | 0x10);
            (*(s32 *)((u8 *)arg0 + 0x1060)) = temp_r3;
        }
    }
    (*(u8 *)((u8 *)arg0 + 0x90)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x90)) + 1);
}
