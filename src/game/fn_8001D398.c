#include "game.h"
#include "game_entity.h"

int abs(int x);
f32 sqrtf(f32 x);
int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
int fn_80129E1C(GameEntity* entity, int sound, int b);
int fn_800E36CC(void* object);
f32 fn_800E9358(const GameVec3* a, const GameVec3* b, f32 current, f32 maxStep);
f32 fn_800E90A4(const GameVec3* a, const GameVec3* b);
void fn_800FE808(GameEntity* entity, f32 speed, f32 angle);
void fn_800FE8C0(GameEntity* entity, int a, int b);
void fn_800FE8D8(GameEntity* entity, int a, int b, int c, int d);
extern const GameVec3 lbl_80214954[3];

/*
 * Turns toward the player and, once near on y and z, picks a follow-up state by where both stand.
 * States 6-8 choose the farthest of three fixed points and move at 1/50 of the z distance to it.
 */
void fn_8001D398(GameEntity* entity) {
    f32 frame = lbl_803381B0->value52484;
    GameEntity* player = &lbl_802C6280;
    int distanceY;
    f32 distance;
    f32 farthest;
    int index;
    u32 i;

    switch (entity->state92) {
    case 0:
        fn_800E348C(entity, 2, 0, 5, 4);
        fn_80129E1C(entity, 2, 1);
        entity->valueA4 = 0.0f;
        entity->state92++;
    case 1:
        fn_800E36CC(entity);
        entity->transform.rotation.y += fn_800E9358(&entity->transform.position, &player->transform.position,
                                                    entity->transform.rotation.y, frame * 0.06981317f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        fn_800FE808(entity, -(frame * 4.0f), entity->transform.rotation.y);
        if (entity->transform.position.y > entity->referenceY + 20.0f && entity->state7E7 == 0) {
            fn_800FE8C0(entity, 1, 0xC);
            break;
        }
        distanceY = entity->transform.position.y - player->transform.position.y;
        distanceY = abs(distanceY);
        distance = entity->transform.position.z - player->transform.position.z;
        if (distance < 0.0f) {
            distance = -distance;
        }
        if (distance < 330.0f && distanceY <= 100.0f) {
            if (player->transform.position.z < 3200.0f) {
                if (entity->transform.position.z <= 3500.0f) {
                    if (player->transform.position.z > entity->transform.position.z) {
                        fn_800FE8D8(entity, 1, 2, 0, 6);
                    } else {
                        fn_800FE8D8(entity, 1, 2, 0, 5);
                    }
                }
            } else if (player->transform.position.z >= 3800.0f) {
                if (entity->transform.position.z >= 3500.0f) {
                    if (player->transform.position.z <= entity->transform.position.z) {
                        fn_800FE8D8(entity, 1, 2, 0, 4);
                    } else {
                        fn_800FE8D8(entity, 1, 2, 0, 3);
                    }
                }
            }
        } else {
            entity->state92++;
        }
        break;
    case 2:
        fn_800E348C(entity, 0, 0, 1, 4);
        entity->state92++;
    case 3:
        fn_800E36CC(entity);
        entity->transform.rotation.y += fn_800E9358(&entity->transform.position, &player->transform.position,
                                                    entity->transform.rotation.y, frame * 0.06981317f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        distanceY = entity->transform.position.y - player->transform.position.y;
        distanceY = abs(distanceY);
        distance = entity->transform.position.z - player->transform.position.z;
        if (distance < 0.0f) {
            distance = -distance;
        }
        if (distance < 330.0f && distanceY <= 100.0f) {
            if (player->transform.position.z < 3200.0f) {
                if (entity->transform.position.z <= 3500.0f) {
                    if (player->transform.position.z > entity->transform.position.z) {
                        fn_800FE8D8(entity, 1, 2, 0, 6);
                    } else {
                        fn_800FE8D8(entity, 1, 2, 0, 5);
                    }
                }
            } else if (player->transform.position.z >= 3800.0f) {
                if (entity->transform.position.z >= 3500.0f) {
                    if (player->transform.position.z <= entity->transform.position.z) {
                        fn_800FE8D8(entity, 1, 2, 0, 4);
                    } else {
                        fn_800FE8D8(entity, 1, 2, 0, 3);
                    }
                }
            } else {
                entity->state92 = 0;
            }
        }
        break;
    case 4:
        fn_800E348C(entity, 2, 0, 5, 4);
        fn_80129E1C(entity, 2, 1);
        entity->valueA4 = 0.0f;
        entity->state92++;
    case 5:
        if (fn_800E36CC(entity) != 0) {
            entity->state92++;
        } else if (entity->transform.position.y > entity->referenceY + 20.0f && entity->state7E7 == 0) {
            fn_800FE8C0(entity, 1, 0xC);
        }
        entity->transform.rotation.y += fn_800E9358(&entity->transform.position, &player->transform.position,
                                                    entity->transform.rotation.y, frame * 0.06981317f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        fn_800FE808(entity, -(frame * 4.0f), entity->transform.rotation.y);
        break;
    case 6:
        farthest = 0.0f;
        for (i = 0, index = 0; i < 3; i++) {
            distance = sqrtf(fn_800E90A4(&entity->transform.position, &lbl_80214954[i]));
            if (distance >= farthest) {
                farthest = distance;
                index = i;
            }
        }
        entity->index9C = index;
        fn_800E348C(entity, 3, 0, 0, 6);
        entity->state7E7 = 1;
        if (entity->transform.rotation.y < 1.5707964f) {
            entity->transform.rotation.y = 0.0f;
        } else {
            entity->transform.rotation.y = 3.1415927f;
        }
        entity->value7EC = 24.0f;
        if (index == 1) {
            entity->value7EC *= 1.3f;
        }
        distance = lbl_80214954[entity->index9C].z - entity->transform.position.z;
        entity->speed7F0 = distance / 50.0f;
        entity->flags7E8 = 0x80000100;
        if (entity->transform.rotation.y <= 1.5707964f) {
            entity->flags7E8 |= 0x2000000;
        } else {
            entity->flags7E8 |= 0x1000000;
        }
        entity->toggle7D2 = 0;
        entity->state92++;
    case 7:
        if (entity->value7EC <= frame * 5.0f) {
            fn_800E348C(entity, 4, 0, 0, 3);
            entity->state92++;
        }
    case 8:
        fn_800E36CC(entity);
        fn_800FE808(entity, entity->speed7F0 * frame, entity->transform.rotation.y);
        if (entity->transform.position.y <= entity->referenceY && entity->state7E7 == 0 &&
            entity->value7EC <= 0.0f) {
            if (sqrtf(fn_800E90A4(&entity->transform.position, &player->transform.position)) >= 450.0f) {
                if (entity->flag7D5 != 0) {
                    fn_800FE8C0(entity, 1, 7);
                } else {
                    fn_800FE8C0(entity, 1, 6);
                }
                entity->flag7D5 = (entity->flag7D5 + 1) & 1;
            } else {
                entity->state92 = 2;
            }
            break;
        }
        if (entity->value7EC > 0.0f) {
            entity->value7EC += frame * 1.4f;
        } else {
            entity->value7EC += frame * 1.1999999f;
        }
        break;
    }
}
