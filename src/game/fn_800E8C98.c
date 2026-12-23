#include "game.h"

void fn_800E8C98(void *arg0) {
    s32 temp_r0;
    u32 var_r11;
    void *var_r9;

    var_r11 = 0U;
    (*(s32 *)((u8 *)arg0 + 0x64)) = (s32) (*(s32 *)((u8 *)arg0 + 0x68));
    var_r9 = (*(s32 *)((u8 *)arg0 + 0x50));
    if (var_r11 < (u32) (*(s32 *)((u8 *)arg0 + 0x58))) {
        do {
            temp_r0 = (*(s32 *)((u8 *)var_r9 + 0x4));
            if (temp_r0 & 1) {
                if (temp_r0 & 2) {
                    (*(s32 *)((u8 *)var_r9 + 0x4)) = (s32) (temp_r0 & 0xFFFFFFFE);
                }
                (*(s32 *)((u8 *)var_r9 + 0x8)) = (s32) (*(s32 *)((u8 *)var_r9 + 0xC));
            }
            var_r11 += 1;
            var_r9 += 0x10;
        } while (var_r11 < (u32) (*(s32 *)((u8 *)arg0 + 0x58)));
    }
}
