#include "game.h"

void fn_8018D1FC(s32, s32, s32, s32, s32);
extern u8 lbl_8023D368[];
extern u8 lbl_8023D450[];

void fn_80132E60(void *arg0) {
    s32 var_r0;

    fn_8018D1FC(arg0, 0x1D, lbl_8023D450, lbl_8023D368, 0);
    if ((s8) (*(u8 *)((u8 *)lbl_803381B0 + 0xF1)) <= 1) {
        if ((*(s32 *)((u8 *)lbl_803381B0 + 0x144)) & 0x40000000) {
            var_r0 = (*(s32 *)((u8 *)arg0 + 0xD4)) | 0x01000000;
            goto block_5;
        }
    } else if ((*(s32 *)((u8 *)lbl_803381B0 + 0x144)) & 0x40000000) {
        var_r0 = (*(s32 *)((u8 *)arg0 + 0xD4)) | 0x200;
block_5:
        (*(s32 *)((u8 *)arg0 + 0xD4)) = var_r0;
    }
}
