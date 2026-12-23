#include "game.h"

void fn_800FE8C0(s32, s32, s32);

void fn_8007BEF0(void *arg0) {
    u8 temp_r0;

    temp_r0 = (*(u8 *)((u8 *)arg0 + 0x94));
    switch ((s32) temp_r0) {
    case 0x48:
        (*(s32 *)((u8 *)lbl_803381B0 + 0x118)) = (s32) ((*(s32 *)((u8 *)lbl_803381B0 + 0x118)) | 0x80000000);
        fn_800FE8C0(arg0, 0, 0);
        return;
    case 0x49:
        fn_800FE8C0(arg0, 0, 0);
        return;
    }
}
