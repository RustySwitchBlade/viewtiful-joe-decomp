#include "game.h"

void fn_800A5158(void *arg0) {
    Game *game = lbl_803381B0;
    s32 var_ctr;
    s32 var_r9;
    void **var_r10;
    void *temp_r11;

    var_ctr = 0x20;
    var_r10 = arg0 + 0x8B4;
    do {
        temp_r11 = *var_r10;
        var_r10 += 1;
        if (temp_r11 != NULL) {
            if (game->flagsAA4 & 0x40000000) {
                (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) & 0xFFFFFFEF);
                var_r9 = (*(s32 *)((u8 *)temp_r11 + 0xD0)) | 0x1000;
            } else {
                (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) | 0x10);
                var_r9 = (*(s32 *)((u8 *)temp_r11 + 0xD0)) & 0xFFFFEFFF;
            }
            (*(s32 *)((u8 *)temp_r11 + 0xD0)) = var_r9;
        }
        var_ctr -= 1;
    } while (var_ctr != 0);
}
