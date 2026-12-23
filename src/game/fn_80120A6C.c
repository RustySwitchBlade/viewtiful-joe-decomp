#include "game.h"

extern u8 lbl_802D95C0[];

void fn_80120A6C(s32 arg0, s16 arg1) {
    u8 *base = lbl_802D95C0;
    u16 var_r0;
    u16 var_r9;

    if (!((*(u16 *)(base + 0x20)) & 0x10)) {
        switch (arg0) {
        case 1:
            var_r0 = (*(u16 *)(base + 0x24)) | 1;
            var_r9 = (*(u16 *)(base + 0x22)) | 1;
            (*(u16 *)(base + 0x24)) = var_r0;
            (*(u16 *)(base + 0x22)) = var_r9;
            return;
        case 2:
            (*(u16 *)(base + 0x24)) = (u16) ((*(u16 *)(base + 0x24)) | 2);
            return;
        case 4:
            var_r0 = (*(u16 *)(base + 0x24)) | 4;
            (*(u16 *)(base + 0x28)) = arg1;
            var_r9 = (*(u16 *)(base + 0x22)) | 2;

            (*(u16 *)(base + 0x24)) = var_r0;
            (*(u16 *)(base + 0x22)) = var_r9;
            return;
        case 8:
            (*(u16 *)(base + 0x24)) = (u16) ((*(u16 *)(base + 0x24)) | 8);
            return;
        }
    }
}
