#include "game.h"
#include "game_entity.h"

f32 cosf(f32 x);
int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
int fn_80129E1C(GameEntity* entity, int sound, int b);
u32 fn_8019D630(void);
f32 fn_800E9358(const GameVec3* a, const GameVec3* b, f32 current, f32 maxStep);
f32 fn_800E9F74(f32 value, int mode);
void fn_800232C4(GameEntity* entity);
void fn_800FE8C0(GameEntity* entity, int a, int b);
int fn_800E36CC(void* object);
void fn_800FE8D8(GameEntity* entity, int a, int b, int c, int d);
void fn_80023370(GameEntity* entity, int a);

/* Bobs near the point at 0x7C4 for 120 frames; on coming within 100 of it in depth, crosses to its far side */
void fn_8001F6E8(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    f32 frame = lbl_803381B0->value52484;
    f32 distance;
    f32 step;

    if (lbl_803381B0->flagsAA4 & 0x40000000) {
        entity->transform.position.y -= frame * 10.0f;
    }
    switch (entity->state92) {
    case 0:
        fn_80129E1C(entity, 0, 1);
        switch ((int)(fn_8019D630() & 3)) {
        case 0:
            fn_80129E1C(entity, 8, 1);
            break;
        case 1:
            fn_80129E1C(entity, 0x15, 1);
            break;
        case 2:
            fn_80129E1C(entity, 0x16, 1);
            break;
        case 3:
            fn_80129E1C(entity, 8, 1);
            break;
        }
        fn_800E348C(entity, 1, 0, 0x11, 4);
        entity->flags8C |= 0x8000;
        entity->transform.rotation.x = 0.0f;
        entity->angle7B0 = 0.0f;
        entity->valueA4 = 120.0f;
        entity->value7B4 = 0.0f;
        entity->state92++;
    case 1:
        entity->transform.rotation.y += fn_800E9358(&entity->transform.position, (GameVec3*)&entity->value7C4,
                                                    entity->transform.rotation.y, 0.10471976f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        if (entity->transform.rotation.y > 1.5707964f) {
            entity->flagsD8 |= 0x100;
        } else {
            entity->flagsD8 &= ~0x100;
        }
        if ((entity->valueA4 = fn_800E9F74(entity->valueA4 - frame, 2)) <= 0.0f) {
            if (entity->flag7D5 != 0) {
                fn_800232C4(entity);
            } else {
                fn_800FE8C0(entity, 1, 0);
            }
            entity->flags8C &= ~0x8000;
            break;
        }
        if (player->kind90 == 1 && player->state91 == 2) {
            entity->transform.position.y +=
                ((entity->value7C8 + 200.0f - entity->transform.position.y) / 30.0f) * frame;
            entity->transform.position.y += cosf(entity->angle7B0) * 1.7f * frame;
            entity->angle7B0 += frame * 0.08f;
            entity->transform.position.z += cosf(entity->value7B4) * 4.6f * frame;
            entity->value7B4 += frame * 0.04f;
        } else {
            entity->transform.position.y +=
                ((entity->value7C8 + 200.0f - entity->transform.position.y) / 20.0f) * frame;
            entity->transform.position.y += cosf(entity->angle7B0) * 2.0f * frame;
            entity->angle7B0 += frame * 0.08f;
            entity->transform.position.z += cosf(entity->value7B4) * 6.0f * frame;
            entity->value7B4 += frame * 0.04f;
        }
        distance = entity->value7CC - entity->transform.position.z;
        if (distance < 0.0f) {
            distance = -distance;
        }
        if (entity->transform.position.z < entity->value7CC) {
            if (distance < 100.0f) {
                entity->state92 = 2;
                entity->valueA8 = 60.0f;
                step = 0.0f;
            } else {
                step = (entity->value7CC - 180.0f - entity->transform.position.z) / 30.0f;
            }
        } else {
            if (distance < 100.0f) {
                entity->state92 = 3;
                entity->valueA8 = 60.0f;
                step = 0.0f;
            } else {
                step = (entity->value7CC + 180.0f - entity->transform.position.z) / 30.0f;
            }
        }
        entity->transform.position.z += step * frame;
        break;
    case 2:
    case 3:
        if ((entity->valueA4 = fn_800E9F74(entity->valueA4 - frame, 2)) <= 0.0f) {
            if (entity->flag7D5 != 0) {
                fn_800232C4(entity);
            } else {
                fn_800FE8C0(entity, 1, 0);
            }
            entity->flags8C &= ~0x8000;
            break;
        }
        if (player->kind90 == 1 && player->state91 == 2) {
            entity->transform.position.y +=
                ((entity->value7C8 + 200.0f - entity->transform.position.y) / 30.0f) * frame;
            if (entity->state92 == 2) {
                entity->transform.position.z +=
                    ((entity->value7CC + 280.0f - entity->transform.position.z) / 40.0f) * frame;
            } else {
                entity->transform.position.z +=
                    ((entity->value7CC - 280.0f - entity->transform.position.z) / 40.0f) * frame;
            }
        } else {
            entity->transform.position.y +=
                ((entity->value7C8 + 200.0f - entity->transform.position.y) / 20.0f) * frame;
            if (entity->state92 == 2) {
                entity->transform.position.z +=
                    ((entity->value7CC + 280.0f - entity->transform.position.z) / 30.0f) * frame;
            } else {
                entity->transform.position.z +=
                    ((entity->value7CC - 280.0f - entity->transform.position.z) / 30.0f) * frame;
            }
        }
        entity->transform.rotation.y += fn_800E9358(&entity->transform.position, (GameVec3*)&entity->value7C4,
                                                    entity->transform.rotation.y, 0.20943952f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        if (entity->transform.rotation.y > 1.5707964f) {
            entity->flagsD8 |= 0x100;
        } else {
            entity->flagsD8 &= ~0x100;
        }
        if ((entity->valueA8 = fn_800E9F74(entity->valueA8 - frame, 2)) <= 0.0f) {
            entity->state92 = 1;
        }
        break;
    }
    if (fn_800E36CC(entity) != 0) {
        fn_80129E1C(entity, 0, 1);
    }
    if (lbl_803381B0->flagsAA4 & 0x10000000) {
        fn_800FE8D8(entity, 1, 7, 0, 1);
    }
    fn_80023370(entity, 0);
}
