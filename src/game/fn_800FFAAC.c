#include "types.h"
#include "game_math.h"

typedef struct Player {
    GameTransform transform;
    u8 pad78[0x8C - 0x78];
    u32 flags8C;
    u8 pad90[2];
    u8 state92;
    u8 pad93;
    u8 state94;
    u8 pad95[0x2D4 - 0x95];
    f32 referenceY;
    u8 pad2D8[0x2EC - 0x2D8];
    f32 angle2EC;
    u8 pad2F0[0x794 - 0x2F0];
    s8 group794;
    u8 pad795;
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

typedef struct WorldObject {
    u8 pad0[0x74];
    f32 value74;
    u8 pad78[0x98 - 0x78];
    f32 value98;
    f32 value9C;
    u8 padA0[0xC4 - 0xA0];
    f32 valueC4;
    u8 padC8[0xD0 - 0xC8];
    u32 flagsD0;
    u8 padD4[0x10B - 0xD4];
    u8 value10B;
    u32 flags10C;
} WorldObject;

typedef struct GameWork {
    u8 pad0[0x52484];
    f32 value52484;
} GameWork;

extern GameWork *lbl_803381B0;
extern u32 lbl_8026E954[];

void fn_800067D0(s8, u32, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, s32);
WorldObject *fn_800C513C(s32, s32, GameVec3 *);
int fn_800E348C(Player *, int, int, int, int);
int fn_800E36CC(Player *);
f32 fn_800E93E8(f32, f32, f32);
void fn_800F9D48(Player *);
void fn_800FE808(Player *, f32, f32);
void fn_800FE8C0(Player *, s32, s32);
s32 fn_80104FE0(Player *);
void fn_8010F614(Player *, s32, s32, s32);
s32 fn_80129D10(s32, s32);

/*
 * State machine on state92; each state runs on into the next. State 0 sets up, spawns object 0x16C or 0x12E and sets
 * state 1 or 2. State 1 sets state 2 once value7EC is at most 5 * step. State 2 moves the entity along angle2EC, then
 * either adds to value7EC or, at referenceY, leaves through fn_800FE8C0. Without flag 0x200 in flags7E8, rotation.y
 * also turns towards angle2EC.
 */
void fn_800FFAAC(Player *e)
{
    f32 step;
    WorldObject *obj;
    GameVec3 offset;

    step = lbl_803381B0->value52484 * e->value1100;
    if (!(e->flags7E8 & 0x200)) {
        e->transform.rotation.y += fn_800E93E8(e->transform.rotation.y, e->angle2EC, step * 0.41887903f);
        while (e->transform.rotation.y >= 3.1415927f) {
            e->transform.rotation.y -= 6.2831855f;
        }
        while (e->transform.rotation.y <= -3.1415927f) {
            e->transform.rotation.y += 6.2831855f;
        }
    }
    switch (e->state92) {
    case 0:
        if (e->flags7E8 & 0x200) {
            if (e->value10FE != 0) {
                fn_80129D10(0, 0x16);
                fn_80129D10(0, 0x46);
            } else {
                fn_80129D10(0, 0x15);
                fn_80129D10(0, 0x45);
            }
            e->transform.rotation.y = e->angle2EC;
            fn_800E348C(e, 6, 0, 0, 2);
            e->state92 = 2;
        } else {
            if (e->value10FE != 0) {
                fn_80129D10(0, 0x16);
                fn_80129D10(0, 0x46);
            } else {
                fn_80129D10(0, 0x14);
                fn_80129D10(0, 0x44);
            }
            e->transform.rotation.y = e->angle2EC;
            fn_800E348C(e, 4, 0, 0, 2);
            e->state92 = 1;
        }
        fn_8010F614(e, 0, 0, 0);
        if (e->state94 == 8 && (e->flags7E8 & 0x200)) {
            offset.x = 0.0f;
            offset.y = 10.0f;
            offset.z = 0.0f;
            fn_800067D0(e->group794, e->flags8C & 0x80000, &e->transform.position, &e->transform.rotation, &offset, &offset, NULL, 0);
            obj = fn_800C513C(0x16C, 1, &offset);
            if (obj != NULL) {
                obj->flagsD0 |= 0x80;
                obj->value74 = 1.5707964f;
                obj->value10B = 4;
                obj->value9C = 0.1f;
                obj->flags10C = 0x01040100;
                obj->valueC4 = 0.9f;
                obj->value98 = 2.0f;
            }
        } else {
            offset.x = 0.0f;
            offset.y = 80.0f;
            offset.z = 0.0f;
            fn_800067D0(e->group794, e->flags8C & 0x80000, &e->transform.position, &e->transform.rotation, &offset, &offset, NULL, 0);
            obj = fn_800C513C(0x12E, 1, &offset);
            if (obj != NULL) {
                obj->flags10C = 0x01040100;
                obj->valueC4 = 0.9f;
                obj->value98 = 2.0f;
            }
        }
        e->value796 = 0;
    case 1:
        if (e->value7EC <= step * 5.0f) {
            fn_800E348C(e, 5, 0, 0, 6);
            e->state92 = 2;
        }
    case 2:
        fn_800E36CC(e);
        if (e->value10FE == 0) {
            if (lbl_8026E954[0] & 0x03030003) {
                if (e->flags7E8 & 1) {
                    if (lbl_8026E954[0] & 0x01010001) {
                        if (e->flags7E8 & 0x02000000) {
                            e->speed7F0 += step * 2.65f;
                        }
                    } else if (lbl_8026E954[0] & 0x02020002) {
                        if (e->flags7E8 & 0x01000000) {
                            e->speed7F0 += step * 2.65f;
                        }
                    }
                } else {
                    e->speed7F0 += step * 2.65f;
                }
                fn_800FE808(e, e->speed7F0, e->angle2EC);
            }
        } else {
            fn_800FE808(e, e->speed7F0 * step, e->angle2EC);
        }
        if (fn_80104FE0(e) == 0) {
            f32 value = e->value7EC;

            if (e->transform.position.y <= e->referenceY && e->state7E7 == 0 && value <= 0.0f) {
                fn_800F9D48(e);
                fn_80129D10(0, 0x5A);
                fn_800FE8C0(e, 1, 1);
            } else if ((lbl_8026E954[0] & 0x100) && value > 0.0f) {
                e->value7EC = value + step * 1.4f;
            } else {
                e->value7EC = value + step * 0.7f;
            }
        }
        break;
    }
}
