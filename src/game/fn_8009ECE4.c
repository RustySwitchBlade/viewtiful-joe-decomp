#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

extern f32 lbl_80338168;

/* The compare of 0x95 against 3 with no branch after it is what an if/else with two
   identical arms leaves behind once the arms are merged. */
void fn_8009ECE4(void *thing)
{
    switch (AT(u8, thing, 0x92)) {
    case 0:
        AT(u32, thing, 0x7A8) |= 0x10;
        if (AT(u8, thing, 0x95) == 3) {
            AT(u32, thing, 0xA14) |= 0x40000000;
        } else {
            AT(u32, thing, 0xA14) |= 0x40000000;
        }
        AT(u32, thing, 0x17C) = (AT(u32, thing, 0x17C) & ~0x08000000) | 0x20000000;
        AT(f32, thing, 0xA4) = 0.0f;
        AT(u8, thing, 0x92)++;
        break;
    case 1:
        AT(f32, thing, 0xA4) += lbl_80338168;
        if (AT(f32, thing, 0xA4) >= 2.0f) {
            AT(u8, thing, 0x92)++;
            AT(u32, thing, 0xA14) |= 0x20000000;
        }
        break;
    }
}
