#include "game.h"
#include "game_entity.h"

#define PI 3.1415927f
#define TAU 6.2831855f

#define WRAP(a)                 \
    while ((a) >= PI) {         \
        (a) -= TAU;             \
    }                           \
    while ((a) <= -PI) {        \
        (a) += TAU;             \
    }

/* What this function stores in a world object from 0x114 on: a position and the entity's 0x90-0x93 bytes */
typedef struct {
    GameVec3 position;
    u32 value;
    u8 kind;
    u8 state;
    u8 sub;
    u8 sub2;
    f32 size;
} OwnerLink;

f32 cosf(f32 x);
u32 fn_8019D630(void);
int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
int fn_800E36CC(void* object);
int fn_8000DD44(GameEntity* entity);
int fn_800FAC90(GameEntity* entity, int a, f32 range);
int fn_80129E1C(GameEntity* entity, int sound, int b);
int fn_800C3358(GameWorldObject* object, int type);
GameWorldObject* fn_800C513C(int type, int a, GameVec3* position);
void fn_80012E44(GameEntity* entity);
void fn_800A23F8(GameEntity* entity, void (*callback)(GameEntity*), int a, int b, f32 c);
void fn_80018CF0(GameEntity* entity, int modeA, int modeB);
void fn_800EA618(void* link, GameEntity* entity, int mode);
void fn_800A1780(GameEntity* entity, const GameVec3* v, f32 a);
void fn_800FE8D8(GameEntity* entity, int a, int b, int c, int d);

/* A state machine on state92: picks angle2EC from the player's side in z (0), waits (1), spawns a type 0x123
   object linked to the entity (2), moves z by the cosine of the advancing angle value7B4 (3), then lets the
   object go and calls fn_800FE8D8 (4) */
void fn_8001171C(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;
    GameWorldObject* object;
    OwnerLink* link;
    GameVec3 v;
    f32 range;

    switch (entity->state92) {
    case 0:
        fn_800E348C(entity, 0x41, 0, 0, 4);
        if (player->transform.position.z > entity->transform.position.z) {
            entity->angle2EC = 0.0f;
        } else {
            entity->angle2EC = PI;
        }
        entity->countFB4 = 0;
        entity->value796 = 0;
        entity->state93 = fn_8019D630() & 3;
        /* every kind passes the same arguments; the original keeps the branches */
        if (entity->state94 == 8 || entity->state94 == 0x81 || entity->state94 == 0x4C) {
            fn_800A23F8(entity, fn_80012E44, 12000, 0, 3.0f);
        } else if (entity->state94 == 0 || entity->state94 == 0xC2 || entity->state94 == 0xC3) {
            if (entity->state95 == 1) {
                fn_800A23F8(entity, fn_80012E44, 12000, 0, 3.0f);
            } else if (entity->state95 == 2) {
                fn_800A23F8(entity, fn_80012E44, 12000, 0, 3.0f);
            } else {
                fn_800A23F8(entity, fn_80012E44, 12000, 0, 3.0f);
            }
        } else {
            fn_800A23F8(entity, fn_80012E44, 12000, 0, 3.0f);
        }
        entity->flags7A8 |= 0x1000;
        fn_80018CF0(entity, 1, 1);
        entity->state92++;
    case 1:
        if (fn_800E36CC(entity) != 0) {
            entity->state92++;
        } else if (fn_8000DD44(entity) != 0) {
            range = 32400.0f;
            if (entity->state94 == 8 || entity->state94 == 0x81) {
                range *= 1.6f;
            }
            if (fn_800FAC90(entity, entity->state93, range) > 0) {
                entity->state92 = 4;
            }
        }
        break;
    case 2:
        fn_800E348C(entity, 0x42, 0, 1, 4);
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 0.0f;
        object = fn_800C513C(0x123, 0x15, &v);
        if (object != NULL) {
            object->value238 = 40.0f;
            object->position90.z = 2.0f;
            object->flags10C = 0x01040100;
            fn_800EA618(&object->unk258, entity, 0);
            link = (OwnerLink*)&object->vector114;
            link->position.x = v.x;
            link->position.y = v.y;
            link->position.z = v.z;
            link->value = 0;
            link->kind = entity->kind90;
            link->state = entity->state91;
            link->sub = entity->state92;
            link->sub2 = entity->state93;
            link->size = object->position90.z;
        }
        entity->objectFE0 = object;
        fn_80129E1C(entity, 0x2E, 0);
        entity->index9C = 0;
        entity->valueA4 = 0.0f;
        entity->state92++;
    case 3:
        if (lbl_803381B0->flagsAA4 & 0x40000000) {
            entity->value100 = lbl_803381B0->value52478 / 10.0f;
            entity->transform.position.z += cosf(entity->value7B4) * 3.0f * (step / 10.0f);
            entity->value7B4 += step / 10.0f * 0.6f;
            WRAP(entity->value7B4)
            entity->alpha277 = 0xFF;
            entity->flags8C &= ~0x10;
            entity->flags8C |= 0x700;
        } else {
            entity->transform.position.z += cosf(entity->value7B4) * 3.0f * step;
            entity->value7B4 += step * 0.6f;
            WRAP(entity->value7B4)
            entity->alpha277 = 0xB4;
            entity->flags8C |= 0x10;
            entity->flags8C &= ~0x700;
        }
        if (fn_800E36CC(entity) != 0) {
            entity->index9C++;
            if (entity->index9C == 2) {
                v.x = 0.0f;
                if (entity->state93 & 1) {
                    v.y = 110.0f;
                } else {
                    v.y = 30.0f;
                }
                if (entity->angle2EC > 1.5707964f) {
                    v.z = -100.0f;
                } else {
                    v.z = 100.0f;
                }
                fn_800A1780(entity, &v, 1.1f);
            }
            if (entity->index9C > 9) {
                entity->state92++;
            }
        } else if (fn_8000DD44(entity) != 0) {
            range = 32400.0f;
            if (entity->state94 == 8 || entity->state94 == 0x81) {
                range *= 1.6f;
            }
            if (fn_800FAC90(entity, entity->state93, range) > 0) {
                entity->state92 = 4;
            }
        }
        entity->valueA4 += step;
        if (entity->valueA4 >= 6.0f) {
            entity->valueA4 = 0.0f;
            fn_80129E1C(entity, 0x2F, 0);
        }
        break;
    case 4:
        entity->flags8C &= ~0x10;
        entity->flags8C |= 0x700;
        entity->alpha277 = 0xFF;
        object = entity->objectFE0;
        if (object != NULL && fn_800C3358(object, 0x123) != 0) {
            object->valueC4 = 0.8f;
            object->flags10C = 0x01040100;
            object->valueD4 = 0;
            object->flagsD0 &= ~0x3000;
            fn_800EA618(&object->unk258, NULL, 0);
            object->valueA4 = 3;
            object->valueA0 = 0.9f;
        }
        entity->objectFE0 = NULL;
        fn_80018CF0(entity, 0, 0);
        entity->flags7A8 &= ~0x1000;
        fn_800FE8D8(entity, 1, 2, 2, entity->state93);
        break;
    }
}
