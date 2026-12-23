#include "game.h"

s32 fn_80129D10(s32, s32);
s32 fn_8019D630(void);

void fn_80061C60(void *arg0) {
    GameEntity *player = &lbl_802C6280;
    s32 temp_r3;

    if (lbl_803381B0->flagsAA4 & 0x40000000) {
        temp_r3 = fn_8019D630() & 3;
        switch (temp_r3) {
        case 0:
            fn_80129D10(0, 0xB4);
            fn_80129D10(0, 0xB5);
            return;
        case 1:
        case 3:
            fn_80129D10(0, 0xB6);
            fn_80129D10(0, 0xB7);
            return;
        default:
        case 2:
            fn_80129D10(0, 0xB8);
            fn_80129D10(0, 0xB9);
            return;
        }
    } else {
        if ((s32) player->pad10E2[2] != 0) {
            if (fn_8019D630() & 1) {
                fn_80129D10(0, 0x94);
                return;
            }
            fn_80129D10(0, 0x95);
            return;
        }
        if (fn_8019D630() & 1) {
            fn_80129D10(0, 0x37);
            return;
        }
        fn_80129D10(0, 0x38);
    }
}
