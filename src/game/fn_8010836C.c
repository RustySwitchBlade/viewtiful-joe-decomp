#include "types.h"
#include "game_math.h"

typedef struct WorldObject {
    u8 pad0[0x40];
    GameVec3 offset;
    u8 pad4C[0x5C - 0x4C];
    f32 value5C;
    u8 pad60[0x74 - 0x60];
    GameVec3 rotation;
    u8 pad80[0x9C - 0x80];
    f32 value9C;
    u8 padA0[0xD0 - 0xA0];
    u32 flagsD0;
    s16 valueD4;
} WorldObject;

typedef struct Item {
    u8 pad0[0xA0];
    s16 indexA0;
} Item;

typedef struct Player {
    GameTransform transform;
    u8 pad78[0x84 - 0x78];
    s32 value84;
    u8 pad88[0x8C - 0x88];
    u32 flags8C;
    u8 pad90[0x92 - 0x90];
    u8 state92;
    u8 pad93[0x9E - 0x93];
    s16 value9E;
    s16 valueA0;
    s16 valueA2;
    f32 valueA4;
    f32 valueA8;
    f32 timerAC;
    f32 timerB0;
    u8 padB4[0x2EC - 0xB4];
    f32 angle2EC;
    u8 pad2F0[0x794 - 0x2F0];
    u8 group794;
    u8 pad795[0x7C4 - 0x795];
    f32 timer7C4;
    f32 timer7C8;
    u8 pad7CC[0x7EC - 0x7CC];
    f32 value7EC;
    u8 pad7F0[0x1100 - 0x7F0];
    f32 value1100;
} Player;

typedef struct GameWork {
    u8 pad0[0xE4];
    s16 valueE4;
    u8 padE6[0xAA4 - 0xE6];
    u32 flagsAA4;
    u32 bitsAA8[2];
    u8 padAB0[0x52484 - 0xAB0];
    f32 value52484;
} GameWork;

extern GameWork *lbl_803381B0;

WorldObject *fn_800C503C(s32, s32, s32, s32);
int fn_800E348C(Player *, int, int, int, int);
int fn_800E36CC(Player *);
Item *fn_800F48A4(f32, int, int, int, int, int, f32, f32, f32, int, u8);
void fn_800F89C4(GameMatrix, GameVec3);
void *fn_80129D10(int, int);
s32 fn_8019D630(void);
f32 fn_8019D6A4(void);
void PSMTXMultVec(GameMatrix, GameVec3 *, GameVec3 *);

/*
 * State machine on state92. State 0 starts an animation and clears the timers. State 1 runs four timers, enabled by
 * valueE4 being at most 3, 2 or 1, that each create an object with fn_800C503C. While valueA2 or valueA0 is nonzero
 * it also creates an item at an offset turned by the entity's rotation, and marks the item's index in bitsAA8.
 */
void fn_8010836C(Player *e)
{
    f32 dt = lbl_803381B0->value52484;
    int index = 0;
    WorldObject *obj;
    Item *item;
    GameMatrix matrix;
    GameVec3 position;

    e->value7EC = dt * e->value1100 * 1.8f;
    switch (e->state92) {
    case 0:
        fn_800E348C(e, 0x5B, 0, 1, 9);
        e->timer7C4 = 0.0f;
        e->timer7C8 = 0.0f;
        e->timerAC = 0.0f;
        e->timerB0 = 0.0f;
        e->transform.rotation.y = e->angle2EC = 0.0f;
        e->state92++;
    case 1:
        fn_800E36CC(e);
        if (lbl_803381B0->valueE4 <= 3) {
            if (!(e->flags8C & 0x400000)) {
                e->timerAC += dt;
            }
            if (e->timerAC >= 20.0f) {
                obj = fn_800C503C(0x129, 1, e->value84, 1);
                if (obj != NULL) {
                    obj->flagsD0 |= 0x2000;
                    obj->offset.x = -30.0f;
                    obj->offset.y = fn_8019D6A4() * 10.0f + 10.0f;
                    obj->offset.z = fn_8019D6A4() * 40.0f + 50.2f;
                    obj->value5C = (f32)((fn_8019D630() & 3) + 5);
                    obj->valueD4 = -1;
                }
                e->timerAC = 0.0f;
            }
        }
        if (lbl_803381B0->valueE4 <= 2) {
            if (!(e->flags8C & 0x400000)) {
                e->timerB0 += dt;
            }
            if (e->timerB0 >= 5.0f) {
                obj = fn_800C503C(0x129, 1, e->value84, 1);
                if (obj != NULL) {
                    obj->flagsD0 |= 0x2000;
                    obj->offset.x = -30.0f;
                    obj->offset.y = fn_8019D6A4() * 5.0f + -14.0f;
                    obj->offset.z = fn_8019D6A4() * 10.0f + -40.2f;
                    obj->value5C = (f32)((fn_8019D630() & 3) + 6);
                    obj->valueD4 = -1;
                    obj->value9C = 0.1f;
                }
                e->timerB0 = 0.0f;
            }
        }
        if (lbl_803381B0->valueE4 <= 1) {
            if (!(e->flags8C & 0x400000)) {
                e->timer7C4 += dt;
            }
            if (e->timer7C4 >= 56.0f) {
                obj = fn_800C503C(0x12A, 1, e->value84, 1);
                if (obj != NULL) {
                    obj->flagsD0 |= 0x2000;
                    obj->offset.x = -80.0f;
                    obj->valueD4 = -1;
                    obj->value9C = 0.08f;
                }
                e->timer7C4 = 0.0f;
            }
            if (!(e->flags8C & 0x400000)) {
                e->timer7C8 += dt;
            }
            if (e->timer7C8 >= 98.0f) {
                obj = fn_800C503C(0x12A, 1, e->value84, 1);
                if (obj != NULL) {
                    obj->flagsD0 |= 0x2000;
                    obj->offset.y = 25.0f;
                    obj->offset.z = 80.0f;
                    obj->flagsD0 |= 0x80;
                    obj->rotation.y = 1.1780972f;
                    obj->valueD4 = -1;
                    obj->value9C = 0.04f;
                }
                e->timer7C8 = 0.0f;
            }
        }
        if (e->valueA2 != 0) {
            position.x = 0.0f;
            position.y = 40.0f;
            position.z = 50.0f;
            fn_800F89C4(matrix, e->transform.rotation);
            PSMTXMultVec(matrix, &position, &position);
            position.x += e->transform.position.x;
            position.y += e->transform.position.y;
            position.z += e->transform.position.z;
            item = fn_800F48A4(0.0f, -1, 0x40007, 0xC, 0, 0xFF, position.x, position.y, position.z, 0, e->group794);
            if (item != NULL) {
                fn_80129D10(1, 0x25);
                if (!(lbl_803381B0->bitsAA8[1] & 0x20)) {
                    index = 0x3A;
                } else if (!(lbl_803381B0->bitsAA8[1] & 0x10)) {
                    index = 0x3B;
                } else if (lbl_803381B0->flagsAA4 & 0x8000000) {
                    if (!(lbl_803381B0->bitsAA8[1] & 8)) {
                        index = 0x3C;
                    } else if (!(lbl_803381B0->bitsAA8[1] & 4)) {
                        index = 0x3D;
                    } else if (!(lbl_803381B0->bitsAA8[1] & 2)) {
                        index = 0x3E;
                    }
                }
                lbl_803381B0->bitsAA8[index >> 5] |= 0x80000000 >> (index & 31);
                item->indexA0 = index;
                e->valueA2--;
                e->valueA8 = 0.0f;
            }
        }
        if (e->valueA0 != 0) {
            if (lbl_803381B0->flagsAA4 & 0x40000000) {
                fn_80129D10(1, 0x24);
            } else {
                fn_80129D10(1, 0x23);
            }
            if (!(lbl_803381B0->bitsAA8[1] & 0x8000)) {
                index = 0x30;
            } else if (!(lbl_803381B0->bitsAA8[1] & 0x4000)) {
                index = 0x31;
            } else if (!(lbl_803381B0->bitsAA8[1] & 0x2000)) {
                index = 0x32;
            } else if (lbl_803381B0->flagsAA4 & 0x8000000) {
                if (!(lbl_803381B0->bitsAA8[1] & 0x1000)) {
                    index = 0x33;
                } else if (!(lbl_803381B0->bitsAA8[1] & 0x800)) {
                    index = 0x34;
                } else if (!(lbl_803381B0->bitsAA8[1] & 0x400)) {
                    index = 0x35;
                } else if (!(lbl_803381B0->bitsAA8[1] & 0x200)) {
                    index = 0x36;
                } else if (!(lbl_803381B0->bitsAA8[1] & 0x100)) {
                    index = 0x37;
                } else if (!(lbl_803381B0->bitsAA8[1] & 0x80)) {
                    index = 0x38;
                } else if (!(lbl_803381B0->bitsAA8[1] & 0x40)) {
                    index = 0x39;
                }
            }
            lbl_803381B0->bitsAA8[index >> 5] |= 0x80000000 >> (index & 31);
            if (e->value9E & 1) {
                position.x = -30.0f;
            } else {
                position.x = 30.0f;
            }
            position.y = 65.0f;
            position.z = 140.0f;
            fn_800F89C4(matrix, e->transform.rotation);
            PSMTXMultVec(matrix, &position, &position);
            position.x += e->transform.position.x;
            position.y += e->transform.position.y;
            position.z += e->transform.position.z;
            item = fn_800F48A4(0.0f, -1, 0x40007, 0x7F, 0, 0xFF, position.x, position.y, position.z, 0, e->group794);
            if (item != NULL) {
                item->indexA0 = index;
            }
            e->value9E++;
            e->valueA4 = 0.0f;
            e->valueA0--;
        }
        break;
    }
}
