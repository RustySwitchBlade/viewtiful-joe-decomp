#include "game.h"
#include "game_entity.h"

typedef struct HitRecord {
    u8 pad0[0x5C];
    u32 flags5C;
} HitRecord;

/* Fields game_entity.h does not name yet. */
typedef struct {
    u8 pad0[0x1056];
    u16 value1056;
} EntityExtra;
#define EX(e) ((EntityExtra *)(e))

s32 fn_80005378(s32 a, s32 b, f32 c);
void fn_80012538(GameEntity* entity);
void fn_80012E44(GameEntity* entity);
void fn_80015054(GameEntity* entity, int a);
void fn_800A241C(GameEntity* entity, void (*callback)(GameEntity*), int a);
void fn_800A26D0(GameEntity* entity);
GameWorldObject* fn_800C503C(int type, int a, u32 b, int c);
int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
int fn_800E36CC(void* object);
void fn_800EA618(void* link, GameEntity* entity, int mode);
void fn_800FA0AC(GameEntity* entity);
void fn_800FA450(GameEntity* entity, int a);
void fn_800FE808(GameEntity* entity, f32 speed, f32 angle);
void fn_800FE8C0(GameEntity* entity, int a, int b);
void fn_800FE8D8(GameEntity* entity, int a, int b, int c, int d);
HitRecord* fn_800FE970(GameEntity* target, GameEntity* entity, s32 bone, GameVec3* offset,
                       f32 radius, u32 flags, s8 power);
int fn_80129E1C(GameEntity* entity, int sound, int b);
void fn_8019BF80(int a);
u32 fn_8019D630(void);

/* State handler driven by state92: states 0, 2, 4, 6, 8 and 10 each start an animation. It leaves
   through fn_800FE8C0, and every call updates value7EC. */
void fn_80017588(GameEntity* e) {
    f32 dt = lbl_803381B0->value52484;
    GameEntity* player = &lbl_802C6280;
    GameWorldObject* object;
    HitRecord* hit;

    switch (e->state92) {
    case 0:
        e->count7D4 = 1;
        if (e->flags7A8 & 0x200) {
            fn_80012538(e);
        }
        fn_80015054(e, 1);
        if (e->state94 == 0x14) {
            fn_80129E1C(e, 0x39, 0);
        } else {
            fn_80129E1C(e, 5, 0);
        }
        if (e->timer7DC > 0.0f) {
            fn_800FA450(player, 1);
        }
        if (e->state1041 == 1) {
            fn_800A26D0(e);
        }
        fn_800A241C(e, fn_80012E44, 1800);
        if (e->state94 == 0x14 && EX(e)->value1056 > 299) {
            EX(e)->value1056 -= 300;
            e->value7D9 = (e->value7D9 + 1) & 1;
            e->value7DA++;
        }
        e->valueA8 = 2.0f;
        fn_800E348C(e, 0x2E, 0, 1, 2);
        e->flags8C &= ~0x8000;
        e->flags7A8 |= 0x10;
        e->state830 = 0;
        e->value105C = 0;
        e->state2C0 = 0;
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
            object = fn_800C503C(0x12D, 0, e->value84, 0);
            if (object != NULL) {
                fn_800EA618(&object->unk258, e, -1);
                object->flagsD0 |= 0x80;
                object->flags10C = 0x1040100;
                object->position.y = -125.0f;
                object->position90.y = 3.0f;
                object->position90.z = 1.6f;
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
            hit = fn_800FE970(player, e, 4, NULL, 55.0f, 0x800, 10);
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
        fn_800E348C(e, 0x25, 0, 0, 2);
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
        fn_800E348C(e, 0x30, 0, 0x10, 3);
        e->value7EC = dt * 1.8f;
        e->speed7F0 = 0.0f;
        fn_80005378(2, 12, 15.0f);
        e->flags8C |= 0x8000;
        e->state830 = 0;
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
        fn_800E348C(e, 0x32, 0, 0, 0);
        e->value7EC = 8.0f;
        e->speed7F0 = 3.0f;
        e->state92++;
    case 7:
        if (fn_800E36CC(e) != 0) {
            e->state92++;
        }
        break;
    case 8:
        fn_800E348C(e, 0x31, 0, 1, 2);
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
        fn_800E348C(e, 0x25, 0, 0, 3);
        fn_80129E1C(e, 11, 0);
        e->flags8C |= 0x8000;
        e->flags7A8 = 1;
        e->state92++;
    case 11:
        if (fn_800E36CC(e) != 0) {
            e->valueA4 = (int)((fn_8019D630() & 7) + 3);
            e->state92++;
        }
        break;
    case 12:
        fn_800E36CC(e);
        e->valueA4 -= dt;
        if (e->valueA4 <= 0.0f) {
            fn_800FE8C0(e, 1, 6);
        }
        break;
    }
    e->value7EC += dt * (e->value7EC > 0.0f ? 1.4f : 0.7f);
    fn_800FE808(e, e->speed7F0 * dt, e->transform.rotation.y);
}

/* State handler driven by state92: state 1 raises target7B8.y to a limit and counts valueA4 down;
   state 2 lowers the entity, not below referenceY, and leaves through fn_800FE8D8. */
void fn_80017C78(GameEntity* e) {
    f32 dt = lbl_803381B0->value52484;
    GameEntity* player = &lbl_802C6280;
    GameWorldObject* object;
    HitRecord* hit;
    GameVec3 offset;

    switch (e->state92) {
    case 0:
        e->count7D4 = 1;
        if (e->flags7A8 & 0x200) {
            fn_80012538(e);
        }
        fn_80015054(e, 1);
        if (e->state94 == 0x14) {
            fn_80129E1C(e, 0x39, 0);
        } else {
            fn_80129E1C(e, 5, 0);
        }
        if (e->timer7DC > 0.0f) {
            fn_800FA450(player, 1);
        }
        if (e->state1041 == 1) {
            fn_800A26D0(e);
        }
        fn_800A241C(e, fn_80012E44, 1800);
        if (e->state94 == 0x14 && EX(e)->value1056 > 299) {
            EX(e)->value1056 -= 300;
            e->value7D9 = (e->value7D9 + 1) & 1;
            e->value7DA++;
        }
        e->valueA8 = 2.0f;
        fn_800E348C(e, 0x35, 0, 1, 2);
        e->flags8C &= ~0x8000;
        e->flags7A8 |= 0x10;
        e->state830 = 0;
        e->value105C = 0;
        e->state2C0 = 0;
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
            object = fn_800C503C(0x12D, 0, e->value84, 0);
            if (object != NULL) {
                fn_800EA618(&object->unk258, e, -1);
                object->flagsD0 |= 0x80;
                object->flags10C = 0x1040100;
                object->position.z = 135.0f;
                object->vector74.x = -1.5707964f;
                object->position90.y = 3.0f;
                object->position90.z = 1.6f;
                object->valueC4 = 0.86f;
                object->valueD4 = -1;
            }
        }
        e->speed7F0 = -16.8f;
        fn_800FE808(e, dt * e->speed7F0, e->transform.rotation.y);
        e->target7B8.y += dt * 4.0f;
        if (e->target7B8.y > 60.000004f) {
            e->target7B8.y = 60.000004f;
        }
        if ((e->flags174 & 0x20) || e->state2C0 == 3) {
            fn_80129E1C(e, 10, 0);
            fn_80005378(2, 12, 15.0f);
            e->state92++;
        } else {
            offset.x = 0.0f;
            offset.y = 0.0f;
            offset.z = 20.0f;
            hit = fn_800FE970(player, e, 2, &offset, 55.0f, 0x800, 10);
            if (hit != NULL) {
                hit->flags5C |= 0x10000;
            }
            if (e->state2C0 == 2) {
                fn_800FA450(player, e->value105C + 1);
                e->state2C0 = 0;
                e->value105C++;
            }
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
        fn_800E348C(e, 0x30, 0, 0x80000010, 0);
        e->value7EC = dt * 1.8f;
        e->speed7F0 = 0.0f;
        e->transform.position.y -= 60.000004f;
        if (e->transform.position.y < e->referenceY) {
            e->transform.position.y = e->referenceY;
        }
        e->value260 = e->transform.position.y;
        fn_80005378(2, 12, 15.0f);
        e->flags8C |= 0x8000;
        e->state830 = 0;
        e->flags7A8 &= ~0x10;
        fn_8019BF80(12);
        fn_800FE8D8(e, 2, 4, 5, 0);
        break;
    }
}
