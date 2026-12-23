#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct { u8 pad[0x1DE8]; u8 *boxes[2]; u8 padF0[2]; s8 count; } Boxes;

s32 fn_801A8614(f32 *pt)
{
    s16 i;
    u8 *b;

    for (i = 0; i < ((Boxes *)lbl_803381B0)->count; i++) {
        b = ((Boxes *)lbl_803381B0)->boxes[i];
        if (AT(f32, b, 0x4) - AT(f32, b, 0x1C) <= pt[0] && pt[0] <= AT(f32, b, 0x4) + AT(f32, b, 0x1C)
            && AT(f32, b, 0x8) - AT(f32, b, 0x20) <= pt[1] && pt[1] <= AT(f32, b, 0x8) + AT(f32, b, 0x20)
            && AT(f32, b, 0xC) - AT(f32, b, 0x24) <= pt[2] && pt[2] <= AT(f32, b, 0xC) + AT(f32, b, 0x24)) {
            return 0;
        }
    }
    return 1;
}
