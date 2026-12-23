#include "game.h"

typedef struct Actor {
    u8 pad0[0x92];
    u8 state92;
    u8 pad93[0x9C - 0x93];
    s16 index9C;
    u8 pad9E[0xA4 - 0x9E];
    f32 timerA4;
    u8 padA8[0x17C - 0xA8];
    u32 flags17C[2];
    u8 pad184[0x804 - 0x184];
    s32 flags804;
} Actor;

#define BIT_SET(bits, n) ((bits)[(n) >> 5] |= 0x80000000 >> ((n) & 31))
#define BIT_CLEAR(bits, n) ((bits)[(n) >> 5] &= ~(0x80000000 >> ((n) & 31)))

/* Steps the flags at 0x17C. State 0 waits for the top bit of flags804; state 1 clears flag i + 1 and sets flag i + 5 for
   i from 0 to 3, one each time timerA4 runs out; state 2 does that for all of them on every call and swaps the flags 9
   and 10 each time timerA4 runs out. */
void fn_800EDE94(Actor *self)
{
    f32 dt = lbl_803381B0->value52484;
    s16 i;

    switch (self->state92) {
    case 0:
        if (self->flags804 < 0) {
            if (lbl_803381B0->flagsA70 & 0x08000000) {
                self->timerA4 = 60.0f;
            } else {
                self->timerA4 = 5.0f;
            }
            self->state92++;
        }
        break;
    case 1:
        self->timerA4 -= dt;
        if (self->timerA4 < 0.0f) {
            BIT_CLEAR(self->flags17C, self->index9C + 1);
            BIT_SET(self->flags17C, self->index9C + 5);
            if (lbl_803381B0->flagsA70 & 0x08000000) {
                self->timerA4 = 60.0f;
            } else {
                self->timerA4 = 5.0f;
            }
            if (++self->index9C > 3) {
                self->flags804 |= 0x40000000;
                self->timerA4 = 0.0f;
                self->state92++;
            }
        }
        break;
    case 2:
        for (i = 0; i <= 3; i++) {
            BIT_CLEAR(self->flags17C, i + 1);
            BIT_SET(self->flags17C, i + 5);
        }
        self->timerA4 -= dt;
        if (self->timerA4 < 0.0f) {
            self->timerA4 = 15.0f;
            if (self->flags17C[0] & 0x400000) {
                self->flags17C[0] &= ~0x400000;
                self->flags17C[0] |= 0x200000;
            } else {
                self->flags17C[0] |= 0x400000;
                self->flags17C[0] &= ~0x200000;
            }
        }
        break;
    }
}
