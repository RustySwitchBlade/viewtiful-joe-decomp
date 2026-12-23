#include "game.h"

void *fn_800C513C(s32, s32, s32);
void fn_800EA618(s32, s32, s32);

void fn_800A0C40(void *arg0, void *arg1, s32 arg2, f32 farg0) {
    void *temp_r30;
    void *temp_r3;

    temp_r3 = fn_800C513C(6, 0x15, arg1);
    if (temp_r3 != NULL) {
        (*(f32 *)((u8 *)temp_r3 + 0x98)) = farg0;
        (*(f32 *)((u8 *)temp_r3 + 0x238)) = (f32) 80.0f;
        temp_r30 = temp_r3 + 0x114;
        fn_800EA618(temp_r3 + 0x258, arg0, arg2);
        (*(u16 *)((u8 *)temp_r3 + 0x220)) = (u16) (*(u16 *)((u8 *)arg0 + 0x1260));
        (*(f32 *)((u8 *)temp_r3 + 0x114)) = (f32) (*(f32 *)((u8 *)arg1 + 0x0));
        (*(f32 *)((u8 *)temp_r30 + 0x4)) = (f32) (*(f32 *)((u8 *)arg1 + 0x4));
        (*(f32 *)((u8 *)temp_r30 + 0x8)) = (f32) (*(f32 *)((u8 *)arg1 + 0x8));
        (*(s32 *)((u8 *)temp_r30 + 0xC)) = arg2;
        (*(u8 *)((u8 *)temp_r30 + 0x10)) = (u8) (*(u8 *)((u8 *)arg0 + 0x90));
        (*(u8 *)((u8 *)temp_r30 + 0x11)) = (u8) (*(u8 *)((u8 *)arg0 + 0x91));
        (*(u8 *)((u8 *)temp_r30 + 0x12)) = (u8) (*(u8 *)((u8 *)arg0 + 0x92));
        (*(u8 *)((u8 *)temp_r30 + 0x13)) = (u8) (*(u8 *)((u8 *)arg0 + 0x93));
        (*(f32 *)((u8 *)temp_r30 + 0x14)) = farg0;
    }
}
