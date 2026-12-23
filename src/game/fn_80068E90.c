#include "game.h"


void fn_80068E90(void *arg0, s16 arg1) {
    s32 var_r11;

    var_r11 = (*(s16 *)((u8 *)arg0 + 0xFAE));
    if (var_r11 < 0) {
        var_r11 += 3;
    }
    if ((s16) (*(s16 *)((u8 *)arg0 + 0xFAC)) < (s32) (var_r11 >> 2)) {
        (*(u16 *)((u8 *)arg0 + 0xB78)) = -1;
        (*(s32 *)((u8 *)arg0 + 0xA14)) = (s32) ((*(s32 *)((u8 *)arg0 + 0xA14)) | 0x40000);
        return;
    }
    (*(u16 *)((u8 *)arg0 + 0xB78)) = arg1;
    (*(f32 *)((u8 *)arg0 + 0xB74)) = (f32) 0.0f;
}
