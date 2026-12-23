#include "types.h"
#include "game_math.h"

typedef struct Player {
    GameTransform transform;
    u8 pad78[0x92 - 0x78];
    u8 state92;
    u8 state93;
    u8 pad94[0x2EC - 0x94];
    f32 angle2EC;
    u8 pad2F0[0x7A8 - 0x2F0];
    u32 flags7A8;
    u8 pad7AC[0x7EC - 0x7AC];
    f32 value7EC;
    u8 pad7F0[0x830 - 0x7F0];
    u8 state830;
    u8 pad831[0x111A - 0x831];
    s16 value111A;
    s16 value111C;
    s16 timer111E;
    u8 pad1120[0x293C - 0x1120];
    s16 value293C;
    s16 value293E;
} Player;

typedef struct GameWork {
    u8 pad0[0xE0];
    s16 valueE0;
    u8 padE2[0xF4 - 0xE2];
    s32 flagsF4;
    u8 padF8[0x52484 - 0xF8];
    f32 value52484;
} GameWork;

extern GameWork *lbl_803381B0;

void fn_800D73B8(s32);
int fn_800E348C(Player *, int, int, int, int);
int fn_800E36CC(Player *);
void fn_800FC564(s32);
void fn_800FE8C0(Player *, int, int);
void *fn_80129D10(int, int);

/*
 * State machine on state92. State 1 lowers position.x and state 3 raises it again, each until fn_800E36CC has
 * returned nonzero twice; state 3 then leaves through fn_800FE8C0. Unless the top bit of GameWork+0xF4 is set,
 * state 0 calls fn_800FC564 with 500 and keeps GameWork's valueE0 from before and after the call.
 */
void fn_80109E14(Player *e)
{
    f32 step = lbl_803381B0->value52484;

    e->value7EC = step * 1.8f;
    switch (e->state92) {
    case 0:
        fn_80129D10(1, 0x16);
        fn_80129D10(1, 0x2C);
        fn_80129D10(1, 0x2D);
        fn_800E348C(e, 0x5C, 0, 1, 0);
        e->flags7A8 |= 0x10;
        fn_800D73B8(2);
        if (lbl_803381B0->flagsF4 >= 0) {
            e->value293C = lbl_803381B0->valueE0;
            fn_800FC564(500);
            e->value293E = lbl_803381B0->valueE0;
            e->timer111E = 90;
        }
        e->flags7A8 &= ~1;
        e->transform.rotation.x = 0.0f;
        e->transform.rotation.y = e->angle2EC = 0.0f;
        e->state92++;
        e->state93 = 0;
    case 1:
        e->transform.position.x -= step * 10.0f;
        if (fn_800E36CC(e) != 0) {
            e->state93++;
            if (e->state93 > 1) {
                e->state92++;
            }
        }
        break;
    case 2:
        fn_800E348C(e, 0x5C, 0, 0x41, 0);
        e->state92++;
        e->state93 = 0;
    case 3:
        e->transform.position.x += step * 10.0f;
        if (fn_800E36CC(e) != 0) {
            e->state93++;
            if (e->state93 > 1) {
                u32 flags = e->flags7A8; /* matching aid: a local, set in two steps, gives the original order */

                e->transform.rotation.z = 0.0f;
                e->state830 = 0;
                e->value111A = 120;
                e->value111C = 190;
                flags |= 0x10000000;
                flags |= 0x11;
                e->flags7A8 = flags;
                fn_800FE8C0(e, 1, 0x17);
            }
        }
        break;
    }
}
