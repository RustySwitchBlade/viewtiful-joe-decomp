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
    u8 pad94[0x2D4 - 0x94];
    f32 referenceY;
    u8 pad2D8[0x2FC - 0x2D8];
    u32 value2FC;
    u8 pad300[0x7A8 - 0x300];
    u32 flags7A8;
    u8 pad7AC[0x7E7 - 0x7AC];
    u8 state7E7;
    u32 flags7E8;
    u8 pad7EC[0x10E4 - 0x7EC];
    u8 value10E4;
} Player;

typedef struct GameWork {
    u8 pad0[0x160];
    u8 value160;
    u8 pad161[0xA88 - 0x161];
    u32 flagsA88;
    u8 padA8C[0xAA4 - 0xA8C];
    u32 flagsAA4;
    u8 padAA8[0x5244E - 0xAA8];
    u8 value5244E;
} GameWork;

extern GameWork *lbl_803381B0;
extern PadState lbl_8026E940;

void fn_800FE8C0(Player *, s32, s32);
void fn_800FF638(Player *, s32);
s32 fn_800FFF8C(Player *);

/*
 * Pad handler for state92 above 1. If fn_800FFF8C returns nonzero it only clears bit 0x10 of flags7A8. Up to state 3,
 * pad bit 0x400 (pressed, or held while flagsAA4 has 0x08000000) sets state90 = 1 and state91 = 0x18. Otherwise a
 * press of bit 0x100 leaves through fn_800FF638 or fn_800FE8C0 and clears bit 0x10 of flags7A8.
 */
void fn_80108AD4(Player *e)
{
    if (e->state92 <= 1) {
        return;
    }
    if (fn_800FFF8C(e) != 0) {
        e->flags7A8 &= ~0x10;
        return;
    }
    if (e->state92 <= 3 && lbl_803381B0->value5244E > 1 &&
        ((lbl_8026E940.pressed & 0x400) ||
         ((lbl_803381B0->flagsAA4 & 0x08000000) && (lbl_8026E940.held & 0x400)))) {
        e->state90 = 1;
        e->state91 = 0x18;
        e->state93 = 1;
        return;
    }
    if ((lbl_8026E940.pressed & 0x100) && !(lbl_803381B0->flagsA88 & 0x40000000)) {
        if (e->state7E7 == 0) {
            if ((lbl_8026E940.held & 0x0C040004) && (e->value2FC & 0xFF000000) == 0x7F000000) {
                e->flags7A8 &= ~0x10;
                e->referenceY = 0.0f;
                fn_800FE8C0(e, 1, 0xC);
                return;
            }
            fn_800FF638(e, 0);
            e->flags7A8 &= ~0x10;
        } else if ((e->value10E4 != 0 || lbl_803381B0->value160 == 8) &&
                   (!(e->flags7E8 & 0x200) || lbl_803381B0->value160 == 7)) {
            fn_800FF638(e, 1);
            e->flags7A8 &= ~0x10;
        }
    }
}
