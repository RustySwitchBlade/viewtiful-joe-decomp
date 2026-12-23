#include "types.h"
#include "game_math.h"

typedef struct PadState {
    u8 pad0[0x14];
    u32 held;
    u32 pressed;
} PadState;

typedef struct Player {
    GameTransform transform;
    u8 pad78[0x90 - 0x78];
    u8 state90;
    u8 state91;
    u8 state92;
    u8 state93;
} Player;

typedef struct GameWork {
    u8 pad0[0xAA4];
    u32 flagsAA4;
    u8 padAA8[0x5244E - 0xAA8];
    u8 value5244E;
} GameWork;

extern GameWork *lbl_803381B0;
extern PadState lbl_8026E940;

/*
 * While value5244E is above 1, pad bit 0x400 (pressed, or held while flagsAA4 has 0x08000000) sets
 * state90 = 1 and state91 = 0x1A, as in fn_80108AD4.
 */
void fn_80109940(Player *e)
{
    if (lbl_803381B0->value5244E > 1 &&
        ((lbl_8026E940.pressed & 0x400) ||
         ((lbl_803381B0->flagsAA4 & 0x08000000) && (lbl_8026E940.held & 0x400)))) {
        e->state90 = 1;
        e->state91 = 0x1A;
        e->state93 = 1;
    }
}
