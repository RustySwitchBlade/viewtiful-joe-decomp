#include "game.h"

/* Controller input words at lbl_8026E940, filled by fn_800F8D7C. */
typedef struct {
    u8 pad0[0x10];
    u32 previous;
    u32 held;
    u32 pressed;
    u32 released;
    u32 repeat;
} PadState;

extern PadState lbl_8026E940;

/* Sets the bit `to` in *word if `source` has the bit `from`. */
static inline void MoveBit(u32 *word, u32 source, u32 from, u32 to)
{
    u32 value = *word;

    *word = (source & from) ? value | to : value;
}

/* Moves button bits in all five input words. With bit 0x20000 of lbl_803381B4, 0x100 becomes 0x800, 0x200 becomes 0x100
   and 0x800 becomes 0x200; without it, 0x100 and 0x800 change places. Does nothing if modeC8C is 8, or if bit 0x40000 of
   lbl_803381B4 or bit 0x4000 of flagsA70 is set. */
void fn_800D88E4(void)
{
    PadState *pad = &lbl_8026E940;
    u32 previous = pad->previous;
    u32 held = pad->held;
    u32 pressed = pad->pressed;
    u32 released = pad->released;
    u32 repeat = pad->repeat;

    if (lbl_803381B0->modeC8C == 8 || (lbl_803381B4 & 0x40000) || (lbl_803381B0->flagsA70 & 0x4000)) {
        return;
    }

    if (lbl_803381B4 & 0x20000) {
        pad->previous = previous & ~0xB00;
        MoveBit(&pad->previous, previous, 0x100, 0x800);
        MoveBit(&pad->previous, previous, 0x200, 0x100);
        MoveBit(&pad->previous, previous, 0x800, 0x200);

        pad->held = held & ~0xB00;
        MoveBit(&pad->held, held, 0x100, 0x800);
        MoveBit(&pad->held, held, 0x200, 0x100);
        MoveBit(&pad->held, held, 0x800, 0x200);

        pad->pressed = pressed & ~0xB00;
        MoveBit(&pad->pressed, pressed, 0x100, 0x800);
        MoveBit(&pad->pressed, pressed, 0x200, 0x100);
        MoveBit(&pad->pressed, pressed, 0x800, 0x200);

        pad->released = released & ~0xB00;
        MoveBit(&pad->released, released, 0x100, 0x800);
        MoveBit(&pad->released, released, 0x200, 0x100);
        MoveBit(&pad->released, released, 0x800, 0x200);

        pad->repeat = repeat & ~0xB00;
        MoveBit(&pad->repeat, repeat, 0x100, 0x800);
        MoveBit(&pad->repeat, repeat, 0x200, 0x100);
        MoveBit(&pad->repeat, repeat, 0x800, 0x200);
    } else {
        pad->previous = previous & ~0x900;
        MoveBit(&pad->previous, previous, 0x100, 0x800);
        MoveBit(&pad->previous, previous, 0x800, 0x100);

        pad->held = held & ~0x900;
        MoveBit(&pad->held, held, 0x100, 0x800);
        MoveBit(&pad->held, held, 0x800, 0x100);

        pad->pressed = pressed & ~0x900;
        MoveBit(&pad->pressed, pressed, 0x100, 0x800);
        MoveBit(&pad->pressed, pressed, 0x800, 0x100);

        pad->released = released & ~0x900;
        MoveBit(&pad->released, released, 0x100, 0x800);
        MoveBit(&pad->released, released, 0x800, 0x100);

        pad->repeat = repeat & ~0x900;
        MoveBit(&pad->repeat, repeat, 0x100, 0x800);
        MoveBit(&pad->repeat, repeat, 0x800, 0x100);
    }
}
