#include "types.h"
#include "game_math.h"

typedef struct Player {
    GameTransform transform;
    u8 pad78[0x8C - 0x78];
    u32 flags8C;
    u8 pad90[0x92 - 0x90];
    u8 state92;
    u8 pad93[0x2D4 - 0x93];
    f32 referenceY;
    u8 pad2D8[0x2EC - 0x2D8];
    f32 angle2EC;
    u8 pad2F0[0x794 - 0x2F0];
    s8 group794;
    u8 pad795;
    u8 value796;
    u8 pad797[0x7E7 - 0x797];
    u8 state7E7;
    u8 pad7E8[0x7EC - 0x7E8];
    f32 value7EC;
    u8 pad7F0[0x1100 - 0x7F0];
    f32 value1100;
} Player;

typedef struct GameWork {
    u8 pad0[0x52484];
    f32 value52484;
} GameWork;

/* What fn_800C513C returns; only the fields used here. */
typedef struct WorldObject {
    u8 pad0[0x98];
    f32 value98;
    u8 pad9C[0xC4 - 0x9C];
    f32 valueC4;
    u8 padC8[0x234 - 0xC8];
    f32 value234;
} WorldObject;

extern GameWork *lbl_803381B0;

void fn_80005108(s32, s32);
void fn_800067D0(s8, u32, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, s32);
WorldObject *fn_800C513C(s32, s32, GameVec3 *);
int fn_800E348C(Player *, int, int, int, int);
int fn_800E36CC(Player *);
void fn_800FE634(Player *, s32);
void fn_800FE8C0(Player *, s32, s32);
s32 fn_80129D10(s32, s32);
void fn_8019BF80(s32);

/*
 * State handler. State 0 sets up, spawns object 0x12E and sets state 1. State 1 adds to value7EC, 1.4 a step while it
 * is positive and 0.7 otherwise, until the entity is at or below referenceY with value7EC at most 0 and state7E7
 * clear; then it leaves through fn_800FE8C0.
 */
void fn_80102828(Player *e)
{
    f32 step = lbl_803381B0->value52484 * e->value1100;
    GameVec3 offset;
    WorldObject *obj;

    switch (e->state92) {
    case 0:
        fn_80129D10(0, 0x12);
        fn_800E348C(e, 4, 0, 0, 0);
        e->transform.rotation.y = e->angle2EC;
        offset.x = -50.0f;
        offset.y = 0.0f;
        offset.z = 0.0f;
        fn_800067D0(e->group794, e->flags8C & 0x80000, &e->transform.position, &e->transform.rotation, &offset, &offset, NULL, 0);
        obj = fn_800C513C(0x12E, 1, &offset);
        if (obj != NULL) {
            obj->value234 = 100.0f;
            obj->valueC4 = 0.9f;
            obj->value98 = 2.0f;
        }
        e->state7E7 = 2;
        fn_8019BF80(0xF);
        e->value796 = 0;
        e->state92 = 1;
    case 1:
        fn_800E36CC(e);
        if (e->transform.position.y <= e->referenceY && e->state7E7 == 0 && e->value7EC <= 0.0f) {
            fn_800FE634(e, 0);
            fn_80129D10(0, 0x5A);
            fn_800FE8C0(e, 1, 1);
            fn_80005108(1, 0);
            break;
        }
        e->value7EC += step * (e->value7EC > 0.0f ? 1.4f : 0.7f);
        break;
    }
}
