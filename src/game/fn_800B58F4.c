#include "game.h"

void fn_800A42C4(s32, s32, s32, s32, s32);
void fn_800EA618(s32, s32, s32);
s32 fn_800F47C8(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32);
void fn_801A8D30(s32, f32);
s32 memset();

void fn_800B58F4(void *arg0) {
    s32 temp_r3;

    memset(arg0 + 0x17C, 0, 8);
    (*(s32 *)((u8 *)arg0 + 0x17C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x17C)) | 0xFFC90000);
    temp_r3 = fn_800F47C8(-1, 7, 0x49, 0, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 0x202, 0);
    if (temp_r3 != 0) {
        fn_800EA618(temp_r3 + 0x250, arg0, 2);
        (*(s32 *)((u8 *)arg0 + 0x1074)) = temp_r3;
    }
    temp_r3 = fn_800F47C8(-1, 7, 0x4A, 0, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 0x202, 0);
    if (temp_r3 != 0) {
        fn_800EA618(temp_r3 + 0x250, arg0, 1);
        (*(s32 *)((u8 *)arg0 + 0x1078)) = temp_r3;
    }
    fn_800A42C4(arg0, 0, 0, 0x80000001, 0);
    fn_801A8D30(arg0, 1.0f);
}
