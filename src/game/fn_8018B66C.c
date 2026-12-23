#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

s32 fn_8018B66C(s32 kind)
{
    switch (kind) {
    case 0:
        if (AT(u32, lbl_803381B0, 0xD4) & 0x10000) return 1;
        break;
    case 6:
        if (AT(u32, lbl_803381B0, 0xD4) & 0x20000) return 1;
        break;
    case 7:
        if (AT(u32, lbl_803381B0, 0xD4) & 0x80000) return 1;
        break;
    case 8:
        if (AT(u32, lbl_803381B0, 0xD4) & 0x40000) return 1;
        break;
    }
    return 0;
}
