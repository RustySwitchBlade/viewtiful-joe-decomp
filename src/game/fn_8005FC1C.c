#include "game.h"

s32 fn_800A0780(s32, s32);
void fn_800A1198(s32);
void fn_800A3B84(s32);
void *fn_800C513C(s32, s32, s32);
void fn_800F947C(s32, s32, s32);
s32 fn_80129D10(s32, s32);

void fn_8005FC1C(void *arg0) {
    register u8 temp_r0 asm("r0");
    register u8 temp_r9 asm("r9");
    register void *temp_r3 asm("r3");

    temp_r9 = (*(u8 *)((u8 *)arg0 + 0x95));
    if (temp_r9 > 1U) {
        temp_r0 = temp_r9 - 2;
        (*(u8 *)((u8 *)arg0 + 0x95)) = temp_r0;
        if (fn_800A0780(arg0, temp_r0) != 0) {
            fn_800F947C(0, arg0 + 0x60, (*(u8 *)((u8 *)arg0 + 0x831)));
        }
    }
    fn_80129D10(0, 0x70);
    temp_r3 = fn_800C513C(0x120, 1, arg0 + 0x19C);
    if (temp_r3 != NULL) {
        (*(f32 *)((u8 *)temp_r3 + 0x9C)) = (f32) 0.1f;
        (*(s32 *)((u8 *)temp_r3 + 0xD0)) = (s32) ((*(s32 *)((u8 *)temp_r3 + 0xD0)) | 0x2000);
    }
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFF6FFF);
    (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) | 0x80000000);
    fn_800A3B84(arg0);
    if ((u8) (*(u8 *)((u8 *)arg0 + 0x95)) > 1U) {
        fn_800A1198(arg0);
    }
}
