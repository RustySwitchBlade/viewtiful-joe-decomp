#include "game.h"

GameEntity *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void *fn_800C503C(s32, s32, s32, s32);

void fn_8014FF04(void *arg0) {
    void *temp_r31;
    void *temp_r3;

    temp_r31 = (*(s32 *)((u8 *)arg0 + 0xD8));
    fn_8009F3C4(-1, 0x162007, 0xBD, 0, 0xFF, 0.0f, (*(f32 *)((u8 *)temp_r31 + 0x184)), (*(f32 *)((u8 *)temp_r31 + 0x188)), (*(f32 *)((u8 *)temp_r31 + 0x18C)), 0x202, (*(u8 *)((u8 *)temp_r31 + 0x831)), (*(u8 *)((u8 *)temp_r31 + 0x794)));
    temp_r3 = fn_800C503C(0x128, 1, (*(s32 *)((u8 *)temp_r31 + 0x84)), 0xD);
    if (temp_r3 != NULL) {
        (*(s32 *)((u8 *)temp_r3 + 0x10C)) = 0x01040100;
        (*(f32 *)((u8 *)temp_r3 + 0x98)) = (f32) 1.5f;
        (*(f32 *)((u8 *)temp_r3 + 0x5C)) = (f32) 0.5f;
        (*(f32 *)((u8 *)temp_r3 + 0x9C)) = (f32) 0.04f;
        (*(u16 *)((u8 *)temp_r3 + 0xD4)) = 0x32;
    }
    temp_r3 = fn_800C503C(0x128, 1, (*(s32 *)((u8 *)temp_r31 + 0x84)), 0xD);
    if (temp_r3 != NULL) {
        (*(s32 *)((u8 *)temp_r3 + 0x10C)) = 0x01040100;
        (*(f32 *)((u8 *)temp_r3 + 0x98)) = (f32) 1.5f;
        (*(s32 *)((u8 *)temp_r3 + 0xD0)) = (s32) ((*(s32 *)((u8 *)temp_r3 + 0xD0)) | 4);
        (*(f32 *)((u8 *)temp_r3 + 0x5C)) = (f32) -0.5f;
        (*(f32 *)((u8 *)temp_r3 + 0x9C)) = (f32) 0.04f;
        (*(u16 *)((u8 *)temp_r3 + 0xD4)) = 0x32;
    }
    temp_r3 = fn_800C503C(0x128, 1, (*(s32 *)((u8 *)temp_r31 + 0x84)), 0x10);
    if (temp_r3 != NULL) {
        (*(s32 *)((u8 *)temp_r3 + 0x10C)) = 0x01040100;
        (*(f32 *)((u8 *)temp_r3 + 0x98)) = (f32) 1.5f;
        (*(f32 *)((u8 *)temp_r3 + 0x5C)) = (f32) 0.5f;
        (*(f32 *)((u8 *)temp_r3 + 0x9C)) = (f32) 0.04f;
        (*(u16 *)((u8 *)temp_r3 + 0xD4)) = 0x32;
    }
    temp_r3 = fn_800C503C(0x128, 1, (*(s32 *)((u8 *)temp_r31 + 0x84)), 0x10);
    if (temp_r3 != NULL) {
        (*(s32 *)((u8 *)temp_r3 + 0x10C)) = 0x01040100;
        (*(f32 *)((u8 *)temp_r3 + 0x98)) = (f32) 1.5f;
        (*(s32 *)((u8 *)temp_r3 + 0xD0)) = (s32) ((*(s32 *)((u8 *)temp_r3 + 0xD0)) | 4);
        (*(f32 *)((u8 *)temp_r3 + 0x5C)) = (f32) -0.5f;
        (*(f32 *)((u8 *)temp_r3 + 0x9C)) = (f32) 0.04f;
        (*(u16 *)((u8 *)temp_r3 + 0xD4)) = 0x32;
    }
}

/* Unreferenced constant left in the pool (likely from a function the linker stripped). */
const f32 lbl_80208D34 __attribute__((section(".rodata"))) = 0.0f;
