#include "game.h"
void *fn_8009F8A4(int kind, int sub) {
    s16 i;
    u8 *e;
    for (i = 0; (u32)i < *(u32 *)((u8 *)lbl_803381B0 + 0x38); i++) {
        e = *(u8 **)((u8 *)lbl_803381B0 + 0x4) + i * 0x1270;
        if (*(u32 *)(e + 0x8C) & 1) {
            if (e[0x94] == kind && e[0x95] == sub) {
                return e;
            }
        }
    }
    return 0;
}
