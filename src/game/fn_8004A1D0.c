#include "game.h"

typedef struct HitRecord {
    u8 pad0[0x5C];
    u32 flags5C;
} HitRecord;

/* What fn_8019D610 returns after following the 0x84 links; only the position is used here. */
typedef struct ModelNode {
    u8 pad0[0xA0];
    GameVec3 positionA0;
} ModelNode;

s32 fn_80005378(s32, s32, f32);
void fn_800067D0(s8, u32, const GameVec3 *, const GameVec3 *, const GameVec3 *, GameVec3 *, GameVec3 *, s32);
void fn_80015054(GameEntity *, s32);
void fn_8004AF6C(GameEntity *, int);
void fn_8004B1A4(GameEntity *);
void fn_800A0C40(GameEntity *, GameVec3 *, int, f32);
void fn_800A1198(GameEntity *);
void *fn_800A2080(void *, GameVec3 *);
void fn_800A241C(GameEntity *, void (*)(GameEntity *, int), int);
void fn_800A2464(GameEntity *);
void fn_800A26D0(GameEntity *);
GameWorldObject *fn_800C503C(int, int, u32, int);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
int fn_800E348C(GameEntity *, int, int, int, int);
int fn_800E36CC(GameEntity *);
f32 fn_800E9F74(f32, int);
void fn_800EA618(void *, GameEntity *, s8);
void fn_800F947C(s32, GameVec3 *, s32);
void fn_800FA0AC(GameEntity *);
void fn_800FA450(GameEntity *, s32);
void fn_800FE8C0(GameEntity *, s32, s32);
HitRecord *fn_800FE970(GameEntity *, GameEntity *, s32, GameVec3 *, f32, u32, s8);
s32 fn_80129D10(s32, s32);
int fn_80129E1C(GameEntity *, int, int);
void fn_8019BF80(s32);
ModelNode *fn_8019D610(u32, s32);
s32 fn_8019D630(void);
f32 fn_8019D6A4(void);
f32 fn_8019D704(void);

/* State handler driven by state92: plays an animation per state, leaves through fn_800FE8C0 and updates value7EC. */
void fn_8004A1D0(GameEntity *e) {
    GameEntity *player = &lbl_802C6280;
    f32 dt = lbl_803381B0->value52484;
    GameVec3 position;
    GameWorldObject *object;

    switch (e->state92) {
    case 0:
        if (e->flags7A8 & 0x200) {
            fn_8004B1A4(e);
        }
        fn_80015054(e, 1);
        fn_80129E1C(e, 5, 0);
        if (e->state1041 == 1) {
            fn_800A26D0(e);
        }
        fn_800A241C(e, fn_8004AF6C, 1800);
        e->valueA4 = 2.0f;
        fn_800E348C(e, 0x17, 0, 1, 2);
        e->state830 = 0;
        e->value105C = 0;
        e->state2C0 = 0;
        e->flags8C &= ~0x8000;
        e->flags7A8 |= 0x10;
        fn_800FA0AC(e);
        if (e->target820.z > e->transform.position.z) {
            e->transform.rotation.y = 0.0f;
        } else {
            e->transform.rotation.y = 3.1415927f;
        }
        e->state7E7 = 2;
        e->value7EC = 48.0f;
        e->speed7F0 = 0.0f;
        e->flags7E8 = 0x80000100;
        e->state92++;
    case 1:
        fn_800E36CC(e);
        if (e->valueF4 == e->valueA4 + 1.0f) {
            object = fn_800C503C(0x12D, 0, e->value84, 0);
            if (object != NULL) {
                fn_800EA618(&object->unk258, e, -1);
                object->flagsD0 |= 0x80;
                object->flags10C = 0x1040100;
                object->position.z = 180.0f;
                object->vector74.x = -1.5707964f;
                object->position90.y = 3.0f;
                object->position90.z = 2.4f;
                object->valueC4 = 0.92f;
                object->valueD4 = -1;
            }
        }
        if ((e->transform.position.y >= e->limit2E0 && e->state7E7 != 0) || e->state2C0 == 3
            || e->referenceY + 500.0f <= e->transform.position.y) {
            fn_80129E1C(e, 10, 0);
            e->state92 = 4;
        } else if (e->transform.position.y <= e->referenceY && e->state7E7 == 0 && e->value7EC <= 0.0f) {
            fn_800067D0((s8)e->group794, e->flags8C & 0x80000, &e->transform.position, &e->transform.rotation, NULL,
                        &position, NULL, 0);
            position.y += 60.0f;
            object = fn_800C513C(0x12C, 1, &position);
            if (object != NULL) {
                object->position90.z = 1.5f;
            }
            if (e->valueFAC > 0) {
                e->state92 = 2;
            } else {
                fn_800FE8C0(e, 3, 0);
            }
        } else {
            GameVec3 offset;
            HitRecord *hit;

            offset.x = 0.0f;
            offset.y = -45.0f;
            offset.z = 0.0f;
            hit = fn_800FE970(player, e, 2, &offset, 65.0f, 0x800, 10);
            if (hit != NULL) {
                hit->flags5C |= 0x10000;
            }
            if (e->state2C0 == 2) {
                fn_800FA450(player, e->value105C + 1);
                e->state2C0 = 0;
                e->value105C++;
            }
        }
        break;
    case 2:
        fn_800E348C(e, 0x1D, 0, 0, 2);
        e->state92++;
    case 3:
        if (fn_800E36CC(e) != 0) {
            e->state830 = 0;
            e->flags7A8 = 1;
            e->flags8C |= 0x9000;
            fn_800FE8C0(e, 1, 6);
        }
        break;
    case 4:
        fn_800E348C(e, 0x1B, 0, 0, 3);
        e->speed7F0 = 0.0f;
        fn_80005378(2, 12, 15.0f);
        e->state830 = 0;
        e->flags8C |= 0x8000;
        e->flags7A8 &= ~0x10;
        fn_8019BF80(12);
        e->state92++;
    case 5:
        e->value7EC = dt * 1.8f;
        if (fn_800E36CC(e) != 0) {
            e->state92++;
        }
        break;
    case 6:
        fn_800E348C(e, 0x1C, 0, 0, 0);
        e->speed7F0 = 0.0f;
        e->state92++;
    case 7:
        if (fn_800E36CC(e) != 0) {
            e->state92++;
        }
        if (e->valueF4 <= 12.0f) {
            e->value7EC = dt * 1.8f - dt * 1.4f;
        }
        break;
    case 8:
        e->state92++;
    case 9:
        fn_800E36CC(e);
        if (e->transform.position.y <= e->referenceY) {
            fn_800067D0((s8)e->group794, e->flags8C & 0x80000, &e->transform.position, &e->transform.rotation, NULL,
                        &position, NULL, 0);
            position.y += 60.0f;
            object = fn_800C513C(0x12C, 1, &position);
            if (object != NULL) {
                object->position90.z = 1.5f;
            }
            if (e->valueFAC <= 0) {
                fn_800FE8C0(e, 3, 0);
            } else {
                e->state92 = 10;
            }
        }
        break;
    case 10:
        fn_800E348C(e, 0x1D, 0, 0, 3);
        fn_80129E1C(e, 11, 0);
        e->flags7A8 = 1;
        e->flags8C |= 0x8000;
        e->state92++;
    case 11:
        if (fn_800E36CC(e) != 0) {
            e->valueA4 = (fn_8019D630() & 7) + 3;
            e->state92++;
        }
        break;
    case 12:
        fn_800E36CC(e);
        e->valueA4 = fn_800E9F74(e->valueA4 - dt, 2);
        if (e->valueA4 <= 0.0f) {
            fn_800FE8C0(e, 1, 6);
        }
        break;
    }
    e->value7EC += dt * (e->value7EC > 0.0f ? 1.4f : 0.7f);
}

void fn_8004A920(GameEntity *e) {
    GameEntity *player = &lbl_802C6280;
    GameVec3 v;
    switch (e->state92) {
    case 0:
        if (e->flags7A8 & 0x200) {
            fn_8004B1A4(e);
        }
        fn_800FA450(player, 2);
        fn_800E348C(e, 0x21, 0, 0, 0);
        fn_80129E1C(e, 5, 0);
        if (e->state1041 == 1) {
            fn_800A2464(e);
            fn_80129D10(0, 0x40);
        }
        v.x = 0.0f;
        e->flags8C |= 0x8000;
        v.y = 100.0f;
        v.z = 0.0f;
        fn_800A0C40(e, &v, 1, 2.0f);
        e->state92++;
    case 1:
        e->flags7A8 |= 0x100;
        e->timer7DC = 10.0f;
        if (!(lbl_803381B0->flagsAA4 & 0x40000000) && e->state1041 == 1) {
            fn_80129D10(0, 0x40);
        }
        if (fn_800E36CC(e) != 0) {
            fn_800FE8C0(e, 1, 0);
        }
        break;
    }
}

/*
 * Creates six world objects (0xE2-0xE5) at nodes linked from the entity, sets vector58 of each from random numbers, plays
 * the sounds, then updates the entity's flags. Nearly the same code as fn_80044F0C, with other constants.
 */
void fn_8004AA7C(GameEntity *e) {
    GameVec3 v;
    u32 i;
    GameWorldObject *object;
    GameEntity *player = &lbl_802C6280;

    if (*(s32 *)((u8 *)e + 0x82C) < 0) {
        fn_800FA450(player, 2);
    }
    fn_800F947C(0, &e->transform.position, e->value831);
    for (i = 0; i <= 5; i++) {
        object = NULL;
        switch (i) {
        case 0:
            v.x = fn_8019D6A4() * 10.0f + 5.0f;
            v.y = (f32)(i * (fn_8019D630() & 3)) + 10.0f;
            v.z = fn_8019D704() * 10.0f;
            object = fn_800C513C(0xE3, 2, &fn_8019D610(e->value84, 2)->positionA0);
            break;
        case 1:
            v.x = fn_8019D6A4() * 20.0f + 5.0f;
            v.y = (f32)(i * (fn_8019D630() & 3)) + 17.0f;
            v.z = fn_8019D704() * 7.0f;
            object = fn_800C513C(0xE2, 2, &fn_8019D610(e->value84, 3)->positionA0);
            break;
        case 2:
            v.x = fn_8019D6A4() * 8.0f;
            v.y = (f32)(i * (fn_8019D630() & 7)) + 8.0f;
            v.z = -4.0f - (f32)(i * (fn_8019D630() & 3));
            object = fn_800C513C(0xE4, 2, &fn_8019D610(e->value84, 5)->positionA0);
            break;
        case 3:
            v.x = fn_8019D6A4() * 12.0f;
            v.y = (f32)(i * (fn_8019D630() & 7)) + 8.0f;
            v.z = (f32)(i * (fn_8019D630() & 3)) + 4.0f;
            object = fn_800C513C(0xE4, 2, &fn_8019D610(e->value84, 8)->positionA0);
            if (object != NULL) {
                object->flagsD0 |= 4;
            }
            break;
        case 4: {
            f32 baseY = 15.0f;

            fn_8019D6A4();
            v.x = 10.0f;
            v.y = (f32)(i * (fn_8019D630() & 3)) + baseY;
            v.z = fn_8019D704() * (f32)i;
            object = fn_800C513C(0xE5, 2, &fn_8019D610(e->value84, 12)->positionA0);
            break;
        }
        case 5:
            fn_8019D6A4();
            v.x = 10.0f;
            v.y = 10.0f - (f32)(i * (fn_8019D630() & 3));
            v.z = fn_8019D704() * 5.0f;
            object = fn_800C513C(0xE5, 2, &fn_8019D610(e->value84, 15)->positionA0);
            if (object != NULL) {
                object->flagsD0 |= 4;
            }
            break;
        }
        if (object != NULL) {
            f32 z;

            object->valueC4 = 0.97f;
            object->vector58.x = -v.x;
            object->vector58.y = v.y;
            z = v.z;
            object->position90.z = 1.7f;
            object->vector58.z = z * 1.7f;
            object->value70 = -1.3f;
            object->value88 = (f32)(i + 2) * 360.0f / 4096.0f;
        }
    }
    if (fn_8019D630() & 1) {
        fn_80129E1C(e, 12, 0);
    } else {
        fn_80129E1C(e, 13, 0);
    }
    fn_80129E1C(e, 8, 0);
    fn_80129D10(0, 0x5C);
    v.x = 0.0f;
    v.y = 60.0f;
    v.z = 0.0f;
    fn_800A2080(e, &v);
    e->flags8C &= ~0x9000;
    e->flags7A8 |= 0x80000000;
    fn_8019BF80(10);
    fn_800A1198(e);
}
