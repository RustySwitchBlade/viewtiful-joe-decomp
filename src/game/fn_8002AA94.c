#include "game.h"
#include "game_entity.h"

void fn_800067D0(int group, u32 flag, const GameVec3* position, const GameVec3* rotation, const GameVec3* a,
                 GameVec3* b, GameVec3* c, int d);
f32 fn_800E91BC(const GameVec3* a, const GameVec3* b);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
int fn_80129E1C(GameEntity* entity, int sound, int b);
void fn_8002DBE0(GameEntity* entity, int a, int b);
int fn_800A42C4(GameEntity* entity, u32 a, int b, u32 flags, int c);
int fn_800E36CC(void* object);
GameWorldObject* fn_800C503C(int type, int a, u32 b, int c);
f32 fn_80032E28(GameEntity* entity);
void fn_800FE8C0(GameEntity* entity, int a, int b);
GameEntity* fn_8002D67C(GameEntity* entity, s8 mode, int index);

/* Turns toward the camera eye (Game+0x19E8), spawns the group of entities (fn_8002D67C) picked by
   state91 and mode9B4, and ends in a transition that depends on state91 */
void fn_8002AA94(GameEntity* entity) {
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
        *(u32*)&entity->valueA1C &= ~0x44;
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
            fn_80129E1C(entity, 0x15, 0);
            fn_80129E1C(entity, 0x33, 0);
            entity->valueA4 = 0.0f;
            entity->state92++;
        }
        break;
    case 2:
        if (entity->valueA4 > 60.0f) {
            entity->state92++;
        }
        break;
    case 3:
        if (entity->state91 == 4) {
            fn_8002D67C(entity, 0, 0);
            fn_8002D67C(entity, 0, 1);
            fn_8002D67C(entity, 0, 2);
            fn_8002D67C(entity, 0, 3);
            fn_8002D67C(entity, 0, 4);
        } else if (entity->state91 == 6) {
            if (entity->mode9B4 == 0) {
                fn_8002D67C(entity, 1, 0);
                fn_8002D67C(entity, 1, 1);
                fn_8002D67C(entity, 1, 2);
                fn_8002D67C(entity, 1, 3);
            } else if (entity->mode9B4 == 1) {
                fn_8002D67C(entity, 1, 6);
                fn_8002D67C(entity, 1, 7);
                fn_8002D67C(entity, 1, 8);
                fn_8002D67C(entity, 1, 9);
                fn_8002D67C(entity, 1, 10);
                fn_8002D67C(entity, 1, 11);
            } else if (entity->mode9B4 == 2) {
                fn_8002D67C(entity, 1, 0);
                fn_8002D67C(entity, 1, 1);
                fn_8002D67C(entity, 1, 2);
                fn_8002D67C(entity, 1, 3);
                fn_8002D67C(entity, 1, 4);
                fn_8002D67C(entity, 1, 5);
                fn_8002D67C(entity, 1, 6);
                fn_8002D67C(entity, 1, 7);
            }
        } else if (entity->state91 == 10) {
            if (entity->mode9B4 == 0) {
                fn_8002D67C(entity, 6, 0);
                fn_8002D67C(entity, 6, 1);
                fn_8002D67C(entity, 6, 2);
                fn_8002D67C(entity, 6, 3);
            } else if (entity->mode9B4 == 1) {
                fn_8002D67C(entity, 6, 6);
                fn_8002D67C(entity, 6, 7);
                fn_8002D67C(entity, 6, 8);
                fn_8002D67C(entity, 6, 9);
                fn_8002D67C(entity, 6, 10);
                fn_8002D67C(entity, 6, 11);
            } else if (entity->mode9B4 == 2) {
                fn_8002D67C(entity, 6, 0);
                fn_8002D67C(entity, 6, 1);
                fn_8002D67C(entity, 6, 2);
                fn_8002D67C(entity, 6, 3);
                fn_8002D67C(entity, 6, 4);
                fn_8002D67C(entity, 6, 5);
                fn_8002D67C(entity, 6, 6);
                fn_8002D67C(entity, 6, 7);
            }
        } else if (entity->state91 == 20) {
            if (entity->mode9B4 == 0) {
                fn_8002D67C(entity, 8, 0);
                fn_8002D67C(entity, 8, 1);
                fn_8002D67C(entity, 8, 2);
                fn_8002D67C(entity, 8, 3);
            } else if (entity->mode9B4 == 1) {
                fn_8002D67C(entity, 8, 6);
                fn_8002D67C(entity, 8, 7);
                fn_8002D67C(entity, 8, 8);
                fn_8002D67C(entity, 8, 9);
                fn_8002D67C(entity, 8, 10);
                fn_8002D67C(entity, 8, 11);
            } else if (entity->mode9B4 == 2) {
                fn_8002D67C(entity, 8, 0);
                fn_8002D67C(entity, 8, 1);
                fn_8002D67C(entity, 8, 2);
                fn_8002D67C(entity, 8, 3);
                fn_8002D67C(entity, 8, 4);
                fn_8002D67C(entity, 8, 5);
                fn_8002D67C(entity, 8, 6);
                fn_8002D67C(entity, 8, 7);
            }
        }
        entity->flagsA24 |= 1;
        entity->valueA18 = 1;
        entity->valueA4 = 0.0f;
        entity->state92++;
        break;
    case 4:
        fn_800E36CC(entity);
        entity->valueA18 |= 1;
        lbl_803381B0->value1BC8 = 500.0f;
        lbl_803381B0->flagsA78 |= 0x800000;
        lbl_803381B0->value1BBC = -0.17453292f;
        fn_800A42C4(entity, 0x8000000E, 0, 1, 6);
        entity->valueA4 = 0.0f;
        entity->state92++;
        break;
    case 5:
        entity->angle2EC = fn_80032E28(entity);
        entity->transform.rotation.y +=
            fn_800E93E8(entity->transform.rotation.y, entity->angle2EC, step * 0.10471976f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        fn_800E36CC(entity);
        if (entity->state91 == 6) {
            if ((*(u32*)&entity->valueA1C & 5) != 1 || entity->transform.position.y < 0.0f) {
                entity->flagsA24 &= ~1;
                entity->valueA4 = 0.0f;
                fn_800FE8C0(entity, 1, 9);
            }
        } else if (entity->state91 == 4) {
            entity->flagsA24 &= ~1;
            fn_800FE8C0(entity, 1, 0xF);
        } else if (entity->state91 == 20) {
            entity->valueA4 = 0.0f;
            fn_800FE8C0(entity, 1, 0x13);
        } else if (entity->state91 == 10) {
            if (*(u32*)&entity->valueA1C & 0x40) {
                entity->flagsA24 &= ~1;
                fn_800FE8C0(entity, 1, 7);
            }
        }
        break;
    }
}
