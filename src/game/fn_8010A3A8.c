#include "types.h"
#include "game_math.h"

typedef struct Player {
    GameTransform transform;
    u8 pad78[0x92 - 0x78];
    u8 state92;
    u8 pad93[0x268 - 0x93];
    GameVec3 offset268;
    u8 pad274[0x2D4 - 0x274];
    f32 referenceY;
    u8 pad2D8[0x2EC - 0x2D8];
    f32 angle2EC;
    u8 pad2F0[0x7B4 - 0x2F0];
    f32 value7B4;
    u8 pad7B8[0x7E7 - 0x7B8];
    u8 state7E7;
    u32 flags7E8;
    f32 value7EC;
    f32 value7F0;
    u8 pad7F4[0x830 - 0x7F4];
    u8 state830;
    u8 pad831[0x1100 - 0x831];
    f32 value1100;
} Player;

typedef struct GameWork {
    u8 pad0[0x52484];
    f32 value52484;
} GameWork;

extern GameWork *lbl_803381B0;

void fn_800D73B8(s32);
int fn_800E348C(Player *, int, int, int, int);
int fn_800E36CC(Player *);
void fn_800E9668(GameTransform *, const GameVec3 *);
void fn_800F93F8(s32);
void fn_800F9D48(Player *);
void fn_800FA450(Player *, s32);
void fn_800FE808(Player *, f32, f32);
void fn_800FE8C0(Player *, int, int);
void fn_800FE8D8(Player *, int, int, int, int);
void fn_8010F73C(Player *, int, int);
s32 fn_80129D10(s32, s32);

/*
 * State machine on state92. State 0 starts an animation and snaps angle2EC and rotation.y to 0 or pi. State 1 moves the
 * entity along angle2EC at speed value7B4, which rises to 0. State 2 starts the next animation and sets value7EC and
 * value7F0. State 3 moves the entity at speed value7F0 until position.y is at or below referenceY while state7E7 is 0
 * and value7EC is not positive. States 4 and 5 start the last animation and leave through fn_800FE8C0/fn_800FE8D8.
 */
void fn_8010A3A8(Player *e)
{
    f32 dt = lbl_803381B0->value52484;
    f32 step = dt * e->value1100;

    switch (e->state92) {
    case 0:
        fn_80129D10(0, 0x16);
        fn_80129D10(0, 0xB2);
        fn_80129D10(0, 0x79);
        fn_800E348C(e, 0x53, 0, 0x10, 2);
        if (e->angle2EC < 1.5707964f) {
            e->transform.rotation.y = e->angle2EC = 0.0f;
        } else {
            e->transform.rotation.y = e->angle2EC = 3.1415927f;
        }
        fn_8010F73C(e, 0xB, 8);
        e->state92++;
    case 1:
        if (fn_800E36CC(e) != 0) {
            e->state92++;
        }
        e->value7B4 += dt * 0.2f;
        if (e->value7B4 > 0.0f) {
            e->value7B4 = 0.0f;
        }
        fn_800FE808(e, e->value7B4 * step, e->angle2EC);
        break;
    case 2:
        fn_800E348C(e, 0x54, 0, 0x10, 2);
        fn_800D73B8(7);
        fn_800F93F8(1);
        e->value7EC = 17.0f;
        e->value7EC *= 0.6f;
        e->value7F0 = -6.6f;
        e->value7F0 *= 0.6f;
        e->flags7E8 = 0x80000100;
        e->state7E7 = 1;
        e->state92++;
    case 3:
        fn_800E36CC(e);
        fn_800FE808(e, e->value7F0 * step, e->angle2EC);
        if (e->transform.position.y <= e->referenceY && e->state7E7 == 0 && e->value7EC <= 0.0f) {
            fn_800F9D48(e);
            fn_80129D10(0, 0x5A);
            e->state92++;
        } else {
            e->value7EC += step * (e->value7EC > 0.0f ? 1.4f : 0.7f);
        }
        fn_800E9668(&e->transform, &e->offset268);
        break;
    case 4:
        fn_800E348C(e, 0x55, 0, 0x10, 0);
        fn_800FA450(e, 2);
        e->state92++;
    case 5:
        if (e->transform.position.y > e->referenceY + 20.0f && e->state7E7 == 0) {
            e->state7E7 |= 1;
        }
        if (fn_800E36CC(e) != 0) {
            e->state830 = 0;
            fn_8010F73C(e, 0xA, 7);
            if (e->transform.position.y > e->referenceY + 20.0f) {
                if (e->state7E7 == 0) {
                    fn_800FE8C0(e, 1, 0xF);
                } else {
                    fn_800FE8D8(e, 1, 0xF, 0, 1);
                }
            } else if (e->state7E7 != 0) {
                fn_800FE8D8(e, 1, 0xF, 0, 1);
            } else {
                fn_800FE8C0(e, 1, 0);
            }
        }
        fn_800E9668(&e->transform, &e->offset268);
        break;
    }
}
