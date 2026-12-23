#include "game.h"

typedef struct Slot {
    s32 value0;
    s32 value4;
    s32 value8;
    u8 padC[0x14 - 0xC];
    f32 value14;
    u16 flags18;
    u16 value1A;
    s32 value1C;
    s32 value20;
} Slot;

typedef struct Slots {
    u8 pad0[0x5234C];
    Slot slots[6];
} Slots;

s16 fn_800E28FC(u32 flags, s32 a, s32 b, s32 c, u32 d)
{
    Slot *s;
    s16 i;

    if (flags & 0x4000000) {
        for (i = 5; i > 1; i--) {
            s = &((Slots *)lbl_803381B0)->slots[i];
            if (s->flags18 == 0) {
                break;
            }
        }
        if (i <= 1) {
            return -1;
        }
    } else {
        i = flags;
        s = &((Slots *)lbl_803381B0)->slots[i];
    }
    s->flags18 = 1;
    if (flags & 0x10000000) {
        s->flags18 = 0x11;
    }
    if (flags & 0x20000000) {
        s->flags18 |= 0x20;
    }
    if (flags & 0x40000000) {
        s->flags18 |= 0x40;
    }
    if (flags & 0x80000000) {
        s->flags18 |= 0x80;
    }
    s->value1A = 0;
    s->value0 = a;
    s->value4 = b;
    s->value8 = a;
    s->value1C = c;
    s->value20 = 0;
    s->value14 = d;
    return i;
}
