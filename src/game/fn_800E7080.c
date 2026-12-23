#include "game.h"

s32 fn_800E7080(void *arg0) {
    s32 var_r0;
    void *temp_r11;

    temp_r11 = (*(s32 *)((u8 *)arg0 + 0x250));
    if ((s32) (*(u8 *)((u8 *)temp_r11 + 0x97)) == 1) {
        if (((*(s32 *)((u8 *)temp_r11 + 0x8C)) & 4) && !((*(s32 *)((u8 *)lbl_803381B0 + 0xA80)) & 0x80000) && ((s32) (*(u8 *)((u8 *)lbl_803381B0 + 0x52432)) != 0)) {
            var_r0 = (*(s32 *)((u8 *)arg0 + 0x8C)) | 4;
        } else {
            goto block_9;
        }
    } else if (((*(s32 *)((u8 *)temp_r11 + 0x8C)) & 4) && !((*(s32 *)((u8 *)lbl_803381B0 + 0xA80)) & 0x20000) && !((*(s32 *)((u8 *)temp_r11 + 0x178)) & 0x01000000)) {
        var_r0 = (*(s32 *)((u8 *)arg0 + 0x8C)) | 4;
        __asm__ volatile("" ::: "memory");
    } else {
block_9:
        var_r0 = (*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFFFFFB;
    }
    (*(s32 *)((u8 *)arg0 + 0x8C)) = var_r0;
    __asm__ volatile("" ::: "memory");
    if ((*(s32 *)((u8 *)arg0 + 0x8C)) & 4) {
        return 1;
    }
    return 0;
}
