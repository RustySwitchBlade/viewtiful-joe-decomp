#include "game.h"

s32 fn_800A0740(s32, s32);
void fn_800DD9A0(s32, s32);
void fn_800E348C(s32, s32, s32, s32, s32);
void fn_800FE8C0(s32, s32, s32);
extern u8 lbl_80217EF8[];

void fn_8005DAB0(void *arg0) {
    u8 temp_r0;
    void *temp_r11;
    void *temp_r11_2;
    void *temp_r9;
    void *temp_r9_2;

    (*(u16 *)((u8 *)arg0 + 0x832)) = 0xA;
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFFF8FF);
    (*(f32 *)((u8 *)arg0 + 0x2E8)) = (f32) 100.0f;
    fn_800DD9A0(arg0, lbl_80217EF8);
    fn_800A0740(arg0, 0);
    fn_800E348C(arg0, 0, 0, 0x11, 0);
    temp_r0 = (*(u8 *)((u8 *)arg0 + 0x95));
    if ((s32) temp_r0 == 1) {
        fn_800FE8C0(arg0, 1, 2);
        (*(f32 *)((u8 *)arg0 + 0x7CC)) = (f32) 540.0f;
        return;
    }
    if ((s32) temp_r0 == 0) {
        *(GameVec3 *)((u8 *)arg0 + 0x7B8) = *(GameVec3 *)((u8 *)arg0 + 0x60);
        fn_800FE8C0(arg0, 1, 1);
        return;
    }
    *(GameVec3 *)((u8 *)arg0 + 0x7B8) = *(GameVec3 *)((u8 *)arg0 + 0x60);
    fn_800FE8C0(arg0, 1, 0);
}
