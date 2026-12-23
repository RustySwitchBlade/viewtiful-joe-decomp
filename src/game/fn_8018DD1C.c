#include "game.h"

void fn_800C53F8(s32);
void fn_801208B0(s32);
void fn_80129D10(s32, s32);
extern f32 lbl_8020CE30[];
extern f32 lbl_8020CE34[];

void fn_8018DD1C(void *arg0) {
    s32 temp_r0;

    temp_r0 = (*(s32 *)((u8 *)arg0 + 0x178));
    if (temp_r0 & 0x100) {
        (*(f32 *)((u8 *)arg0 + 0x998)) = (f32) lbl_8020CE30[0];
        (*(s32 *)((u8 *)arg0 + 0x178)) = (s32) (temp_r0 & 0xFFFFFEFF);
        fn_80129D10(0, 0x52);
        fn_801208B0((*(s32 *)((u8 *)arg0 + 0xB6C)));
        fn_800C53F8(arg0);
        (*(f32 *)((u8 *)arg0 + 0x980)) = (f32) lbl_8020CE34[0];
    }
}
