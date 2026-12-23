#include "game.h"

void fn_800A1198(s32);
void *fn_800C513C(s32, s32, void *);
void fn_800F947C(s32, s32, u8);
void fn_80129E1C(s32, s32, s32);

void fn_8007AD08(void *arg0) {
    void *temp_r3;

    temp_r3 = fn_800C513C(0x120, 1, arg0 + 0x19C);
    if (temp_r3 != NULL) {
        (*(f32 *)((u8 *)temp_r3 + 0x98)) = (f32) 2.1f;
        (*(f32 *)((u8 *)temp_r3 + 0x9C)) = (f32) 0.1f;
    }
    fn_800F947C(0, arg0 + 0x60, (*(u8 *)((u8 *)arg0 + 0x831)));
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFFEFFF);
    (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) | 0x80000000);
    fn_80129E1C(arg0, 3, 0);
    fn_800A1198(arg0);
}
