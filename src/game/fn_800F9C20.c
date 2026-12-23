#include "game.h"

void fn_800F99F0(s32);
s32 fn_80129D10(s32, s32);

typedef struct View0 { u8 pad0[0xE0]; u16 vE0; u16 vE2; u8 padE4[0x8EC]; s32 v9D0; s32 v9D4; } View0;
typedef struct View1 { u8 pad0[0x112A]; s16 v112A; } View1;
void fn_800F9C20(void *arg0, s32 arg1) {
    register s16 temp_r9_3 asm("r9");
    s32 temp_r10;
    s32 temp_r9;
    s32 temp_r9_2;
    u16 temp_r9_4;

    temp_r9 = ((View0 *)lbl_803381B0)->v9D4;
    if (temp_r9 <= 0xF9) {
        if (arg1 != 0) {
            fn_800F99F0(arg0);
            return;
        }
        if ((s32) ((View0 *)lbl_803381B0)->v9D0 != temp_r9) {
            fn_800F99F0(arg0);
            temp_r9_2 = ((View0 *)lbl_803381B0)->v9D4;
            temp_r10 = temp_r9_2 + 1;
            ((View0 *)lbl_803381B0)->v9D4 = temp_r10;
            if (((u32) temp_r9_2 <= 0xF9U) && (temp_r10 == (s32) (((temp_r9_2 + 1) / 50) * 0x32))) {
                fn_80129D10(0, 0x93);
                fn_80129D10(0, 0xF);
            }
            temp_r9_3 = ((((View0 *)lbl_803381B0)->v9D4 / 50) * 0xC8) + 0x1F4;
            ((View0 *)lbl_803381B0)->vE2 = temp_r9_3;
            if (temp_r9_3 > 0x5DC) {
                ((View0 *)lbl_803381B0)->vE2 = 0x5DC;
            }
            temp_r9_4 = ((View0 *)lbl_803381B0)->vE0;
            if ((s32) ((s16) temp_r9_4 + ((View1 *)arg0)->v112A) > 0x5DB) {
                ((View1 *)arg0)->v112A = (s16) (0x5DC - temp_r9_4);
            }
            if ((s16) ((View1 *)arg0)->v112A < 0) {
                ((View1 *)arg0)->v112A = 0;
            }
        }
    }
}
