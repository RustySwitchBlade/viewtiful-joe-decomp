#include "game.h"

void fn_800A270C(s32, s32);
s32 fn_800A7EF8(s32);
void fn_800FE8C0(s32, s32, s32);

void fn_800A7E48(void *arg0) {
    u8 temp_r0;
    register u8 *data asm("r30") = (u8 *)arg0 + 0x5e8;

    temp_r0 = (*(u8 *)((u8 *)arg0 + 0x90));
    if (((s32) temp_r0 != 3) && ((s32) temp_r0 != 5) && (fn_800A7EF8(arg0) == 0) && ((s32) (*(u8 *)((u8 *)arg0 + 0x830)) != 0xFF) && ((s16) (*(s16 *)(data + 0x102)) != 0)) {
        fn_800A270C(arg0, 0xA);
        lbl_803381B0->value5246E += (*(u16 *)((u8 *)arg0 + 0xFAC));
        if ((s16) (*(u16 *)((u8 *)arg0 + 0xFAC)) < 0) {
            fn_800FE8C0(arg0, 3, 0);
            (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) | 0x10);
        }
    }
}
