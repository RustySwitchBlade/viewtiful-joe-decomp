#include "game.h"

void fn_800EA618(s32, s32, s32);
void *fn_800F47C8(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32);

void fn_80094B24(void *arg0) {
    u8 temp_r10;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;

    temp_r10 = (*(u8 *)((u8 *)arg0 + 0x95));
    (*(u16 *)((u8 *)arg0 + 0xFAC)) = 0x3E8;
    (*(u16 *)((u8 *)arg0 + 0x2CA)) = 2;
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) | 0x10100000);
    switch ((s32) temp_r10) {
    case 1:
        break;
    case 0:
        temp_r3 = fn_800F47C8(-1, 7, 0xB7, 0, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 0x202, 0);
        (*(s32 *)((u8 *)arg0 + 0x1060)) = temp_r3;
        if (temp_r3 != NULL) {
            fn_800EA618(temp_r3 + 0x250, arg0, 4);
            (*(s32 *)((u8 *)temp_r3 + 0x178)) = (s32) ((*(s32 *)((u8 *)temp_r3 + 0x178)) | 0x80000);
        }
        temp_r3_2 = fn_800F47C8(-1, 7, 0xBB, 0, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 0x202, 0);
        (*(s32 *)((u8 *)arg0 + 0x1064)) = temp_r3_2;
        if (temp_r3_2 != NULL) {
            fn_800EA618(temp_r3_2 + 0x250, arg0, 4);
            (*(u8 *)((u8 *)temp_r3_2 + 0x277)) = 0x80;
            (*(s32 *)((u8 *)temp_r3_2 + 0x178)) = (s32) ((*(s32 *)((u8 *)temp_r3_2 + 0x178)) | 0x80000);
            (*(s32 *)((u8 *)temp_r3_2 + 0x8C)) = (s32) ((*(s32 *)((u8 *)temp_r3_2 + 0x8C)) | 0x10);
        }
        break;
    case 2:
        temp_r3_3 = fn_800F47C8(-1, 7, 0xED, 0, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 0x202, 0);
        (*(s32 *)((u8 *)arg0 + 0x1068)) = temp_r3_3;
        if (temp_r3_3 != NULL) {
            fn_800EA618(temp_r3_3 + 0x250, arg0, 4);
            (*(s32 *)((u8 *)temp_r3_3 + 0x178)) = (s32) ((*(s32 *)((u8 *)temp_r3_3 + 0x178)) | 0x80000);
            if ((s32) (*(u8 *)((u8 *)arg0 + 0x94)) == 0xE7) {
                (*(f32 *)((u8 *)temp_r3_3 + 0x60)) = (f32) 0.0f;
                (*(f32 *)((u8 *)temp_r3_3 + 0x64)) = (f32) 0.27f;
                (*(f32 *)((u8 *)temp_r3_3 + 0x68)) = (f32) -0.16f;
            }
        }
        break;
    }
    (*(u8 *)((u8 *)arg0 + 0x90)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x90)) + 1);
}
