#include "game.h"

typedef struct HitRecord {
    u8 pad0[0x5C];
    u32 flags5C;
} HitRecord;

s32 fn_80005378(s32, s32, f32);
void fn_80015054(GameEntity *, s32);
void fn_8004AF6C(GameEntity *, int);
void fn_8004B1A4(GameEntity *);
void fn_800A241C(GameEntity *, void (*)(GameEntity *, int), int);
void fn_800A26D0(GameEntity *);
GameWorldObject *fn_800C503C(int, int, u32, int);
int fn_800E348C(GameEntity *, int, int, int, int);
int fn_800E36CC(GameEntity *);
f32 fn_800E9F74(f32, int);
void fn_800EA618(void *, GameEntity *, s8);
void fn_800FA0AC(GameEntity *);
void fn_800FA450(GameEntity *, s32);
void fn_800FE808(GameEntity *, f32, f32);
void fn_800FE8C0(GameEntity *, s32, s32);
void fn_800FE8D8(GameEntity *, int, int, int, int);
HitRecord *fn_800FE970(GameEntity *, GameEntity *, s32, GameVec3 *, f32, u32, s8);
int fn_80129E1C(GameEntity *, int, int);
void fn_8019BF80(s32);
s32 fn_8019D630(void);

/* State handler driven by state92: plays an animation per state, leaves through fn_800FE8C0, then updates value7EC
 * and calls fn_800FE808 with speed7F0. */
void fn_800496E4(GameEntity *e) {
    GameEntity *player = &lbl_802C6280;
    f32 dt = lbl_803381B0->value52484;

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
        e->valueA8 = 2.0f;
        fn_800E348C(e, 0x16, 0, 1, 2);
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
        e->value7EC = 20.8f;
        e->speed7F0 = -16.8f;
        e->flags7E8 = 0x80000100;
        e->state92++;
    case 1:
        fn_800E36CC(e);
        if (e->valueF4 == e->valueA8 + 1.0f) {
            GameWorldObject *object = fn_800C503C(0x12D, 0, e->value84, 0);

            if (object != NULL) {
                fn_800EA618(&object->unk258, e, -1);
                object->flagsD0 |= 0x80;
                object->flags10C = 0x1040100;
                object->position.y = -125.0f;
                object->position90.y = 3.0f;
                object->position90.z = 2.4f;
                object->valueC4 = 0.86f;
                object->valueD4 = -1;
            }
        }
        if ((e->flags174 & 0x20) || e->state2C0 == 3) {
            fn_80129E1C(e, 10, 0);
            fn_80005378(2, 12, 15.0f);
            e->state92 = 4;
        }
        if (e->transform.position.y <= e->referenceY && e->state7E7 == 0 && e->value7EC <= 0.0f) {
            if (e->valueFAC <= 0) {
                fn_800FE8C0(e, 3, 0);
            } else {
                e->state92 = 2;
            }
        } else {
            GameVec3 offset;
            HitRecord *hit;

            offset.x = 0.0f;
            offset.y = 35.0f;
            offset.z = 0.0f;
            hit = fn_800FE970(player, e, 1, &offset, 65.0f, 0x800, 10);
            if (hit != NULL) {
                hit->flags5C |= 0x10000;
            }
        }
        if (e->state2C0 == 2) {
            fn_800FA450(player, e->value105C + 1);
            e->state2C0 = 0;
            e->value105C++;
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
        fn_800E348C(e, 0x18, 0, 0x10, 3);
        e->value7EC = dt * 1.8f;
        e->speed7F0 = 0.0f;
        fn_80005378(2, 12, 15.0f);
        e->state830 = 0;
        e->flags8C |= 0x8000;
        e->flags7A8 &= ~0x10;
        fn_8019BF80(12);
        e->state92++;
    case 5:
        e->value7EC = dt * 1.8f - dt * 1.4f;
        if (fn_800E36CC(e) != 0) {
            e->state92++;
        }
        break;
    case 6:
        fn_800E348C(e, 0x1A, 0, 0, 0);
        e->value7EC = 8.0f;
        e->speed7F0 = 3.0f;
        e->state92++;
    case 7:
        if (fn_800E36CC(e) != 0) {
            e->state92++;
        }
        break;
    case 8:
        fn_800E348C(e, 0x19, 0, 1, 2);
        e->state92++;
    case 9:
        fn_800E36CC(e);
        if (e->transform.position.y <= e->referenceY) {
            if (e->valueFAC <= 0) {
                fn_800FE8C0(e, 3, 0);
            } else {
                e->state92 = 10;
            }
            e->speed7F0 = 2.3f;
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
    fn_800FE808(e, e->speed7F0 * dt, e->transform.rotation.y);
}

/* State handler driven by state92: state 1 moves the entity with fn_800FE808 and goes to state 2 on flag 0x20 of
 * flags174 or when state2C0 is 3; once valueA4 has run out it leaves if position.y is not above referenceY.
 * State 2 lowers it, not below referenceY, and leaves through fn_800FE8D8. */
void fn_80049D70(GameEntity *e) {
    GameEntity *player = &lbl_802C6280;
    f32 dt = lbl_803381B0->value52484;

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
        e->valueA8 = 2.0f;
        fn_800E348C(e, 0x15, 0, 1, 2);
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
        e->valueA4 = 60.0f;
        e->angle7B0 = e->transform.position.y;
        e->target7B8.y = 0.0f;
        e->state92++;
    case 1:
        fn_800E36CC(e);
        if (e->valueF4 == e->valueA8 + 1.0f) {
            GameWorldObject *object = fn_800C503C(0x12D, 0, e->value84, 0);

            if (object != NULL) {
                fn_800EA618(&object->unk258, e, -1);
                object->flagsD0 |= 0x80;
                object->flags10C = 0x1040100;
                object->position.z = 185.0f;
                object->vector74.x = -1.5707964f;
                object->position90.y = 3.0f;
                object->position90.z = 2.4f;
                object->valueC4 = 0.86f;
                object->valueD4 = -1;
            }
        }
        e->speed7F0 = -16.8f;
        fn_800FE808(e, e->speed7F0 * dt, e->transform.rotation.y);
        e->target7B8.y += dt * 4.0f;
        if (e->target7B8.y > 60.000004f) {
            e->target7B8.y = 60.000004f;
        }
        if ((e->flags174 & 0x20) || e->state2C0 == 3) {
            fn_80129E1C(e, 10, 0);
            fn_80005378(2, 12, 15.0f);
            e->state92++;
        } else {
            GameVec3 offset;
            HitRecord *hit;

            offset.x = 0.0f;
            offset.y = -40.0f;
            offset.z = 0.0f;
            hit = fn_800FE970(player, e, 2, &offset, 65.0f, 0x800, 10);
            if (hit != NULL) {
                hit->flags5C |= 0x10000;
            }
        }
        if (e->state2C0 == 2) {
            fn_800FA450(player, e->value105C + 1);
            e->state2C0 = 0;
            e->value105C++;
        }
        e->valueA4 -= dt;
        if (e->valueA4 < 0.0f) {
            if (e->transform.position.y <= e->referenceY) {
                if (e->valueFAC <= 0) {
                    fn_800FE8C0(e, 3, 0);
                } else {
                    fn_800FE8D8(e, 2, 4, 10, 0);
                }
            }
        } else {
            e->value7EC = dt * 1.8f;
        }
        break;
    case 2:
        fn_800E348C(e, 0x18, 0, 0x80000010, 0);
        e->value7EC = dt * 1.8f;
        e->speed7F0 = 0.0f;
        e->transform.position.y -= 60.000004f;
        if (e->transform.position.y < e->referenceY) {
            e->transform.position.y = e->referenceY;
        }
        e->value260 = e->transform.position.y;
        fn_80005378(2, 12, 15.0f);
        e->state830 = 0;
        e->flags8C |= 0x8000;
        e->flags7A8 &= ~0x10;
        fn_8019BF80(12);
        fn_800FE8D8(e, 2, 4, 5, 0);
        break;
    }
}
