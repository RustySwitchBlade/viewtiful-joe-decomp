#include "game.h"
#include "game_entity.h"

int fn_800A42C4(GameEntity* entity, u32 a, int b, u32 flags, int c);
int fn_80129E1C(GameEntity* entity, int sound, int b);
void fn_800067D0(int group, u32 flag, const GameVec3* position, const GameVec3* rotation, const GameVec3* a,
                 GameVec3* b, GameVec3* c, int d);
f32 fn_800E91BC(const GameVec3* a, const GameVec3* b);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
int fn_800E36CC(void* object);
f32 cosf(f32 x);
void fn_800FE8C0(GameEntity* entity, int a, int b);

/* Swaying flight: turns toward the camera and drifts on three cosine waves around the player */
void fn_8003D9A8(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    u8 step = entity->state92;
    f32 frame = lbl_803381B0->value52484;
    GameVec3 a;
    GameVec3 b;
    f32 angle;

    switch (step) {
    case 0:
        lbl_803381B0->value1BC8 = 420.0f;
        lbl_803381B0->value1BBC = 0.101647004f;
        lbl_803381B0->value1BA8 = 110.0f;
        lbl_803381B0->flagsA78 &= ~0x800000;
        fn_800A42C4(entity, 0x80000004, 0, 1, 4);
        entity->valueA4 = 0.0f;
        fn_80129E1C(entity, 1, 0);
        entity->angle2EC = 1.5707964f;
        entity->flags7A8 = (entity->flags7A8 | 0x20) & ~1;
        entity->state92++;
        entity->state93 = step;
    case 1:
        fn_800067D0((s8)entity->group794, entity->flags8C & 0x80000, &entity->transform.position,
                    &entity->transform.rotation, NULL, &a, &b, 0);
        angle = fn_800E91BC(&a, &lbl_803381B0->position19E8) + 0.7853982f;
        entity->transform.rotation.y += fn_800E93E8(b.y, angle, frame * 0.10471976f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        fn_800E36CC(entity);
        entity->transform.position.x += cosf(entity->value7AC) * 5.0f * frame;
        entity->value7AC += frame * 0.02f;
        if (entity->transform.position.x < 0.0f) {
            entity->transform.position.x = 0.0f;
        }
        if (entity->transform.position.x > 250.0f) {
            entity->transform.position.x = 250.0f;
        }
        entity->transform.position.y += cosf(entity->angle7B0) * 3.0f * frame;
        entity->angle7B0 += frame * 0.06f;
        entity->transform.position.z += cosf(entity->value7B4) * 8.0f * frame;
        entity->value7B4 += frame * 0.04f;
        if (entity->transform.position.z > player->transform.position.z + 300.0f) {
            entity->transform.position.z -= 4.0f;
        }
        if (entity->transform.position.z < player->transform.position.z - 300.0f) {
            entity->transform.position.z += 4.0f;
        }
        if ((entity->valueA4 += frame) >= 180.0f) {
            if (entity->value7D1 & 1) {
                fn_800FE8C0(entity, 1, 3);
            } else {
                fn_800FE8C0(entity, 1, 4);
            }
        } else if (entity->transform.position.y < 100.0f) {
            fn_800FE8C0(entity, 1, 1);
        }
        break;
    }
    if (entity->transform.rotation.y > 1.5707964f) {
        entity->flagsD8 |= 0x100;
    } else {
        entity->flagsD8 &= ~0x100;
    }
}
