#include "game.h"
#include "game_entity.h"

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

extern GameVec3 lbl_802153E8[];
void fn_800067D0(int group, u32 flag, const GameVec3* position, const GameVec3* rotation, const GameVec3* a,
                 GameVec3* b, GameVec3* c, int d);
f32 fn_800E91BC(const GameVec3* a, const GameVec3* b);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
int fn_80129E1C(GameEntity* entity, int sound, int b);
void fn_8002DBE0(GameEntity* entity, int a, int b);
int fn_800A42C4(GameEntity* entity, u32 a, int b, u32 flags, int c);
int fn_800E36CC(void* object);
GameWorldObject* fn_800C503C(int type, int a, u32 b, int c);
int fn_8002DCF4(GameEntity* entity);
GameEntity* fn_8002D67C(GameEntity* entity, s8 mode, int index);
u32 fn_8019D630(void);
f32 fn_80032D24(GameVec3 position);
void fn_8019CAC0(void* p);
void fn_8019C5C0(GameEntity* entity);
void fn_800FE8C0(GameEntity* entity, int a, int b);

/* Turns toward the camera eye (Game+0x19E8) and moves between the positions of lbl_802153E8, 11 for each
   z band (fn_8002DCF4). State 2 picks a random one, the even states after it the next one, and both spawn
   entities with fn_8002D67C; the odd states from 3 wait for valueA1C bit 0x20 and then take the position of
   link1074. State 24 removes link1074 and ends */
void fn_8002B338(GameEntity* entity) {
    f32 step = lbl_803381B0->value52484;
    GameVec3 a;
    GameVec3 b;
    GameWorldObject* object;
    f32 angle;

    fn_800067D0((s8)entity->group794, entity->flags8C & 0x80000, &entity->transform.position,
                &entity->transform.rotation, NULL, &a, &b, 0);
    angle = fn_800E91BC(&a, &lbl_803381B0->position19E8);
    entity->transform.rotation.y += fn_800E93E8(b.y, angle, step * 0.41887903f);
    while (entity->transform.rotation.y >= 3.1415927f) {
        entity->transform.rotation.y -= 6.2831855f;
    }
    while (entity->transform.rotation.y <= -3.1415927f) {
        entity->transform.rotation.y += 6.2831855f;
    }
    entity->valueA4 += step;
    switch (entity->state92) {
    case 0:
        fn_80129E1C(entity, 0x16, 0);
        entity->flags8C &= ~0x8000;
        entity->flags7A8 |= 0x10;
        fn_8002DBE0(entity, 0, 2);
        fn_800A42C4(entity, 0x2C, 0, 0, 3);
        entity->valueA18 = 0;
        entity->state92++;
    case 1:
        fn_800E36CC(entity);
        if (entity->flags174 & 0x10000) {
            object = fn_800C503C(0x12F, 1, entity->value84, 2);
            if (object != NULL) {
                object->flagsD0 |= 0x2000;
                object->position90.z = 0.2f;
                object->value10B = 2;
                object->value238 = 40.0f;
                object->value88 = 87.890625f;
                object->value9C = 0.06f;
                object->valueD4 = -1;
            }
            entity->flags8C &= ~0x4;
            entity->state92++;
            entity->timer9D4 = 0.0f;
            entity->valueA4 = 0.0f;
            entity->index9C = fn_8002DCF4(entity) * 11;
            lbl_803381B0->value1BC8 = 500.0f;
            lbl_803381B0->flagsA78 |= 0x800000;
            lbl_803381B0->value1BBC = -0.17453292f;
        }
        break;
    case 2:
        if (entity->valueA4 > 5.0f) {
            fn_80129E1C(entity, 0x2F, 0);
            fn_8002D67C(entity, 2, 0);
            entity->value9E = (u8)(fn_8019D630() % 11);
            if (ABS(fn_80032D24(lbl_802153E8[entity->index9C + entity->value9E])) < 50.0f) {
                entity->value9E++;
                if (entity->value9E < 0 || entity->value9E > 10) {
                    entity->value9E = 0;
                }
            }
            entity->link1074 = fn_8002D67C(entity, 5, (u8)(entity->index9C + entity->value9E));
            entity->valueA4 += 1.0f;
            entity->state92++;
        }
        break;
    case 4:
    case 6:
    case 8:
    case 10:
    case 12:
    case 14:
    case 16:
    case 18:
    case 20:
    case 22:
        if (entity->valueA4 > 5.0f) {
            if (entity->link1074 != NULL) {
                if (entity->link1074->objectFE0 != NULL) {
                    fn_8019CAC0(entity->link1074->objectFE0);
                    entity->link1074->objectFE0 = NULL;
                }
                fn_8019C5C0(entity->link1074);
                entity->link1074 = NULL;
            }
            entity->value9E++;
            if (entity->value9E < 0 || entity->value9E > 10) {
                entity->value9E = 0;
            }
            fn_80129E1C(entity, 0x2F, 0);
            if (fn_8019D630() & 2) {
                fn_8002D67C(entity, 2, 0);
                entity->link1074 = fn_8002D67C(entity, 5, (u8)(entity->index9C + entity->value9E));
            } else {
                entity->link1074 = fn_8002D67C(entity, 3, 0);
                fn_8002D67C(entity, 4, (u8)(entity->index9C + entity->value9E));
            }
            entity->state92++;
        }
        break;
    case 3:
    case 5:
    case 7:
    case 9:
    case 11:
    case 13:
    case 15:
    case 17:
    case 19:
    case 21:
    case 23:
        if (*(u32*)&entity->valueA1C & 0x20) {
            *(u32*)&entity->valueA1C &= ~0x20;
            entity->transform.position = entity->link1074->transform.position;
            *(GameVec3*)&entity->value25C = entity->transform.position;
            entity->valueA4 = 0.0f;
            if ((entity->mode9B4 == 0 || entity->mode9B4 == 1) && entity->state92 == 15) {
                entity->state92 = 24;
            } else {
                entity->state92++;
            }
        }
        break;
    case 24:
        if (entity->valueA4 > 30.0f) {
            if (entity->link1074->objectFE0 != NULL) {
                fn_8019CAC0(entity->link1074->objectFE0);
                entity->link1074->objectFE0 = NULL;
            }
            fn_8019C5C0(entity->link1074);
            entity->link1074 = NULL;
            entity->valueA4 = 0.0f;
            entity->valueA18 |= 1;
            entity->flags8C |= 0x8004;
            entity->flags7A8 &= ~0x10;
            fn_800FE8C0(entity, 1, 7);
        }
        break;
    }
}
