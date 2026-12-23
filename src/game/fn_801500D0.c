#include "game.h"

s32 fn_80188E78(s32, s32);
void fn_801894D8(s32);
void fn_8018A744(s32, s32);
void fn_8018ADAC(s32, s32);
s32 fn_8018AF60(s32, s32);
void fn_8019C7CC(s32);
void fn_8019CF9C(s32);

void fn_801500D0(void *arg0) {
    register u8 temp_r9 asm("r9");

    fn_8018ADAC(arg0, 0);
    temp_r9 = (*(u8 *)((u8 *)arg0 + 0x90));
    switch ((s32) temp_r9) {
    case 0x0:
        { register u8 next asm("r0"); next = temp_r9 + 1; (*(u8 *)((u8 *)arg0 + 0x90)) = next; }

    case 0x1:
        if (fn_80188E78(arg0, 1) != 0) {
            (*(u8 *)((u8 *)arg0 + 0x90)) = 0x64U;
            return;
        }
        return;
    case 0x64:
        (*(s32 *)((u8 *)lbl_803381B0 + 0xC5C)) = (s32) ((*(s32 *)((u8 *)lbl_803381B0 + 0xC5C)) | 0x80000000);
        (*(u8 *)((u8 *)arg0 + 0x90)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x90)) + 1);
        return;
    case 0x65:
        if (fn_8018AF60(arg0, 4) == 0) {
            fn_8019C7CC((*(s32 *)((u8 *)arg0 + 0xD8)));
            fn_8019C7CC((*(s32 *)((u8 *)arg0 + 0xDC)));
            fn_801894D8(1);
            fn_8018A744(arg0, 0);
            fn_8019CF9C(arg0);
        }
        break;
    }
}
