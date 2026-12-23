#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct Part {
    u8 pad0[0x80];
    u8 *hits[32];
    s16 x100;
    s16 count;
} Part;

s32 fn_80005378(s32, s32, f32);
void fn_80129E1C(void *, s32, s32);

void fn_800B7214(u8 *entity)
{
    Part *part = (Part *)(entity + 0x5E8);
    if (part->count == 0) return;
    if (AT(u32, lbl_803381B0, 0xAA4) & 0x40000000) {
        s16 i;
        for (i = 0; i < part->count; i++) {
            if (part->hits[i] == AT(u8 *, entity, 0x1060)) {
                AT(u32, entity, 0xA14) |= 0x80000000;
                fn_80005378(2, 0x1E, 20.0f);
                fn_80129E1C(entity, 4, 0);
            }
        }
    }
    if (AT(s32, entity, 0xA14) >= 0) fn_80005378(2, 0xA, 10.0f);
}
