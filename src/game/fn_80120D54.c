#include "game.h"

extern u8 lbl_802DBFB4[];

void fn_80120D54(void *arg0) {
    void *var_r10;
    s32 var_ctr;
    u16 *temp_r11;
    u16 temp_r9;

    var_ctr = 0x40;
    var_r10 = lbl_802DBFB4;
    do {
        temp_r9 = (*(u16 *)((u8 *)var_r10 + 0x0));
        if (((s32) temp_r9 != 0) && (temp_r9 & 8)) {
            temp_r11 = (*(s32 *)((u8 *)var_r10 + 0x14));
            (*(u16 *)((u8 *)var_r10 + 0x0)) = (u16) (temp_r9 & 0xFFF7);
            (*(u16 *)((u8 *)var_r10 + 0xA)) = (u16) ((*(u16 *)((u8 *)var_r10 + 0xA)) | 0x40);
            if (temp_r11 != NULL) {
                *temp_r11 &= 0xFFFD;
            }
        }
        var_r10 += 0x7C;
        var_ctr -= 1;
    } while (var_ctr != 0);
    (*(u16 *)((u8 *)arg0 + 0x22)) = (u16) ((*(u16 *)((u8 *)arg0 + 0x22)) & 0xFFFE);
}
