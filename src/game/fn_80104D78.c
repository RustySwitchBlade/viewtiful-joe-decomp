#include "types.h"
#include "game_math.h"

typedef struct Player {
    GameTransform transform;
    u8 pad78[0x92 - 0x78];
    u8 state92;
    u8 state93;
    u8 pad94[0x2D4 - 0x94];
    f32 referenceY;
    u8 pad2D8[0x2EC - 0x2D8];
    f32 angle2EC;
    u8 pad2F0[0x796 - 0x2F0];
    u8 value796;
    u8 pad797[0x7E7 - 0x797];
    u8 state7E7;
    u32 flags7E8;
    f32 value7EC;
    f32 speed7F0;
    u8 pad7F4[0x10FE - 0x7F4];
    s16 value10FE;
    f32 value1100;
} Player;

typedef struct GameWork {
    u8 pad0[0xF4];
    u32 flagsF4;
    u8 padF8[0xAA4 - 0xF8];
    u32 flagsAA4;
    u8 padAA8[0x52484 - 0xAA8];
    f32 value52484;
} GameWork;

extern GameWork *lbl_803381B0;

int fn_800E348C(Player *, int, int, int, int);
int fn_800E36CC(Player *);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
void fn_800F9D48(Player *);
void fn_800FE808(Player *, f32 speed, f32 angle);
void fn_800FE8C0(Player *, int, int);
s32 fn_80104FE0(Player *);
s32 fn_80129D10(s32, s32);

/*
 * Turns the entity towards angle2EC, then runs a state machine on state92. State 0 starts animation 5 and sets
 * value7EC and speed7F0, from value10FE unless state93 is set. State 1 moves the entity by speed7F0 and changes
 * value7EC until the entity is at or below referenceY with state7E7 clear and value7EC not above 0.
 */
void fn_80104D78(Player *e)
{
    f32 step = lbl_803381B0->value52484 * e->value1100;

    e->transform.rotation.y += fn_800E93E8(e->transform.rotation.y, e->angle2EC, step * 0.41887903f);
    while (e->transform.rotation.y >= 3.1415927f) {
        e->transform.rotation.y -= 6.2831855f;
    }
    while (e->transform.rotation.y <= -3.1415927f) {
        e->transform.rotation.y += 6.2831855f;
    }
    switch (e->state92) {
    case 0:
        fn_800E348C(e, 5, 0, 0, 4);
        if (e->state93 != 0) {
            e->value7EC = step * 0.9f;
            e->speed7F0 = 0.0f;
        } else {
            e->value7EC = step * 0.9f;
            e->value7EC += e->value10FE * 1.2f * step;
            e->speed7F0 = step;
            if (e->value10FE != 0) {
                e->speed7F0 = step + e->value10FE * 2.0f * step;
            }
            e->state7E7 = 1;
            e->flags7E8 = 0x80000000;
        }
        e->value796 = 0;
        e->state92++;
    case 1:
        fn_800E36CC(e);
        fn_800FE808(e, e->speed7F0 * step, e->angle2EC);
        if (fn_80104FE0(e) == 0) {
            if (e->transform.position.y <= e->referenceY && e->state7E7 == 0 && e->value7EC <= 0.0f) {
                fn_80129D10(0, 0x5A);
                fn_800FE8C0(e, 1, 1);
            } else {
                e->value7EC += step * (e->value7EC > 0.0f ? 1.4f : 0.7f);
            }
        }
        break;
    }
}

/*
 * When bit 0x800000 of flagsAA4 and bit 0x40 of flagsF4 are set and value7EC is below 5.0f times the time step, calls
 * fn_800F9D48 and fn_800FE8C0(e, 1, 0xE) and returns 1; otherwise returns 0.
 */
s32 fn_80104FE0(Player *e)
{
    GameWork *game = lbl_803381B0;
    f32 step = game->value52484;

    if ((game->flagsAA4 & 0x800000) && e->value7EC < step * 5.0f && (game->flagsF4 & 0x40)) {
        fn_800F9D48(e);
        fn_800FE8C0(e, 1, 0xE);
        return 1;
    }
    return 0;
}
