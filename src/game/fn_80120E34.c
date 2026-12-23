#include "game.h"

extern u8 lbl_802DBFB4[];

void fn_80120E34(void *arg0) {
    void *var_r11;
    s32 var_ctr;
    u16 temp_r0;

    var_ctr = 0x40;
    var_r11 = lbl_802DBFB4;
    do {
        temp_r0 = (*(u16 *)((u8 *)var_r11 + 0x0));
        if (((s32) temp_r0 != 0) && (temp_r0 & 0x10)) {
            (*(u16 *)((u8 *)var_r11 + 0x0)) = (u16) (temp_r0 & 0xFFEF);
            (*(u16 *)((u8 *)var_r11 + 0xA)) = (u16) ((*(u16 *)((u8 *)var_r11 + 0xA)) | 1);
        }
        var_r11 += 0x7C;
        var_ctr -= 1;
    } while (var_ctr != 0);
    (*(u16 *)((u8 *)arg0 + 0x22)) = (u16) ((*(u16 *)((u8 *)arg0 + 0x22)) & 0xFFFD);
}
