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
void fn_80018DA8(GameEntity* entity);
void fn_800A0C40(GameEntity* entity, const GameVec3* v, int mode, f32 speed);
void fn_800A241C(GameEntity* entity, void (*callback)(GameEntity*), int a);
void fn_800A2464(GameEntity* entity);
void fn_800A26D0(GameEntity* entity);
GameWorldObject* fn_800C503C(int type, int a, u32 b, int c);
int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
int fn_800E36CC(void* object);
void fn_800EA618(void* link, GameEntity* entity, int mode);
void fn_800FA0AC(GameEntity* entity);
void fn_800FA450(GameEntity* entity, int a);
void fn_800FE8C0(GameEntity* entity, int a, int b);
HitRecord* fn_800FE970(GameEntity* target, GameEntity* entity, s32 bone, GameVec3* offset,
                       f32 radius, u32 flags, s8 power);
void fn_80129D10(int a, int b);
int fn_80129E1C(GameEntity* entity, int sound, int b);
void fn_8019BF80(int a);
u32 fn_8019D630(void);

/* State handler driven by state92: states 0, 2, 4, 6, 8 and 10 each start an animation. It leaves
   through fn_800FE8C0, and every call updates value7EC. */
void fn_8001815C(GameEntity* e) {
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
        if (e->state1041 == 1) {
            fn_800A26D0(e);
        }
        if (e->timer7DC > 0.0f) {
            fn_800FA450(player, 1);
        }
        fn_800A241C(e, fn_80012E44, 1800);
        if (e->state94 == 0x14 && EX(e)->value1056 > 299) {
            EX(e)->value1056 -= 300;
            e->value7D9 = (e->value7D9 + 1) & 1;
            e->value7DA++;
        }
        e->valueA4 = 2.0f;
        fn_800E348C(e, 0x3D, 0, 1, 2);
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
                object->position90.z = 1.6f;
                object->valueC4 = 0.92f;
                object->valueD4 = -1;
            }
        }
        if ((e->transform.position.y >= e->limit2E0 && e->state7E7 != 0) || e->state2C0 == 3 ||
            e->referenceY + 1500.0f <= e->transform.position.y) {
            fn_80129E1C(e, 10, 0);
            e->state92 = 4;
        } else if (e->transform.position.y <= e->referenceY && e->state7E7 == 0 && e->value7EC <= 0.0f) {
            if (e->valueFAC <= 0) {
                fn_800FE8C0(e, 3, 0);
            } else {
                e->state92 = 2;
            }
        } else {
            offset.x = 0.0f;
            offset.y = 0.0f;
            offset.z = -10.0f;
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
        fn_800E348C(e, 0x3E, 0, 0, 3);
        e->speed7F0 = 0.0f;
        fn_80005378(2, 12, 15.0f);
        e->flags8C |= 0x8000;
        e->state830 = 0;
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
        fn_800E348C(e, 0x3F, 0, 0, 0);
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
        fn_800E348C(e, 0x31, 0, 1, 0);
        e->state92++;
    case 9:
        fn_800E36CC(e);
        if (e->transform.position.y <= e->referenceY) {
            if (e->valueFAC <= 0) {
                fn_800FE8C0(e, 3, 0);
            } else {
                e->state92 = 10;
            }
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
}

void fn_8001887C(GameEntity* entity) {
    GameVec3 v;

    switch (entity->state92) {
    case 0:
        entity->count7D4 = 1;
        if (entity->flags7A8 & 0x200) {
            fn_80012538(entity);
        }
        fn_800E348C(entity, 0x3A, 0, 0, 0);
        if (entity->state94 == 0x14) {
            fn_80129E1C(entity, 0x39, 0);
        } else {
            fn_80129E1C(entity, 5, 0);
        }
        if (entity->state1041 == 1) {
            fn_800A2464(entity);
            fn_80129D10(0, 0x40);
        }
        entity->flags8C |= 0x8000;
        v.x = 0.0f;
        v.y = entity->value7C * 110.0f;
        v.z = 0.0f;
        fn_800A0C40(entity, &v, 1, 2.0f);
        entity->state92++;
    case 1:
        fn_80018DA8(entity);
        if (!(lbl_803381B0->flagsAA4 & 0x40000000) && entity->state1041 == 1) {
            fn_80129D10(0, 0x40);
        }
        if (fn_800E36CC(entity) != 0) {
            fn_800FE8C0(entity, 1, 7);
        }
        break;
    }
}
