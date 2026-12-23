#include "game.h"
#include "game_entity.h"

int abs(int x);
f32 sqrtf(f32 x);
int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
int fn_80129E1C(GameEntity* entity, int sound, int b);
int fn_800E36CC(void* object);
f32 fn_800E9358(const GameVec3* a, const GameVec3* b, f32 current, f32 maxStep);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
f32 fn_800E90A4(const GameVec3* a, const GameVec3* b);
void fn_800FE808(GameEntity* entity, f32 speed, f32 angle);
void fn_800FE8C0(GameEntity* entity, int a, int b);
void fn_800FE8D8(GameEntity* entity, int a, int b, int c, int d);
void fn_8001EB18(GameEntity* entity, int mode);

/* Turns to face the player (sharply if far off), then waits */
void fn_80019778(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;
    f32 turn;

    switch (entity->state92) {
    case 0:
        fn_80129E1C(entity, 0, 1);
        if (fn_800E9358(&entity->transform.position, &player->transform.position, entity->transform.rotation.y,
                        6.2831855f) > 1.5707964f) {
            fn_800E348C(entity, 1, 0, 5, 2);
            if (player->transform.position.z > entity->transform.position.z) {
                entity->angle2EC = 0.0f;
            } else {
                entity->angle2EC = 3.1415927f;
            }
            entity->state92 = 2;
        } else {
            fn_800E348C(entity, 0, 0, 1, 4);
            entity->state92++;
        }
        entity->valueA4 = 0.0f;
    case 1:
        fn_800E36CC(entity);
        entity->transform.rotation.y += fn_800E9358(&entity->transform.position, &player->transform.position,
                                                    entity->transform.rotation.y, step * 0.06981317f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        if ((entity->valueA4 += step) >= 60.0f) {
            fn_800FE8C0(entity, 1, 1);
        }
        break;
    case 2:
        fn_800E36CC(entity);
        turn = fn_800E93E8(entity->transform.rotation.y, entity->angle2EC, step * 0.06981317f);
        entity->transform.rotation.y += turn;
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        if (turn == 0.0f) {
            entity->state92 = 0;
        }
        if ((entity->valueA4 += step) >= 60.0f) {
            fn_800FE8C0(entity, 1, 1);
        }
        break;
    }
}

/* Turns toward the player while moving forward (states 0-1) or backward (states 2-3), then picks the next
 * state from the y and z distances to the player */
void fn_80019A50(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;
    int distanceY;
    int distance;

    switch (entity->state92) {
    case 0:
        fn_800E348C(entity, 1, 0, 1, 8);
        fn_80129E1C(entity, 1, 1);
        entity->flags7A8 &= ~0x40;
        entity->state92++;
    case 1:
        fn_800E36CC(entity);
        entity->transform.rotation.y += fn_800E9358(&entity->transform.position, &player->transform.position,
                                                    entity->transform.rotation.y, step * 0.06981317f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        fn_800FE808(entity, step * 2.0f, entity->transform.rotation.y);
        if (entity->transform.position.y > entity->referenceY + 20.0f && entity->state7E7 == 0) {
            fn_800FE8C0(entity, 1, 0xC);
            break;
        }
        distance = entity->transform.position.z - player->transform.position.z;
        distanceY = entity->transform.position.y - player->transform.position.y;
        distance = abs(distance);
        distanceY = abs(distanceY);
        if (distanceY >= 100.0f) {
            distance = 15000;
        }
        if (distance <= 330.0f) {
            if (distance <= 240.00002f || (distance <= 290.0f && distanceY < 300.0f)) {
                fn_8001EB18(entity, 5);
            }
        } else if (entity->toggle7D2 > 2 && distance > 400.0f) {
            fn_8001EB18(entity, 8);
        } else if (distance > 330.0f) {
            if (entity->flag7D0 == 0) {
                fn_800FE8C0(entity, 1, 0xB);
            } else if (distanceY < 300.0f && distance < 160.0f) {
                fn_800FE8D8(entity, 1, 2, 0, 2);
            } else if (distance >= 650.0f) {
                fn_800FE8D8(entity, 1, 2, 0, 1);
            } else {
                fn_800FE8D8(entity, 1, 2, 0, 0);
            }
        }
        break;
    case 2:
        fn_800E348C(entity, 2, 0, 1, 8);
        fn_80129E1C(entity, 2, 1);
        entity->valueA4 = 0.0f;
        entity->state92++;
    case 3:
        fn_800E36CC(entity);
        entity->valueA4 += step;
        entity->transform.rotation.y += fn_800E9358(&entity->transform.position, &player->transform.position,
                                                    entity->transform.rotation.y, step * 0.06981317f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        fn_800FE808(entity, -(step * 2.0f), entity->transform.rotation.y);
        if (entity->transform.position.y > entity->referenceY + 20.0f && entity->state7E7 == 0) {
            fn_800FE8C0(entity, 1, 0xC);
            break;
        }
        distance = entity->transform.position.z - player->transform.position.z;
        distanceY = entity->transform.position.y - player->transform.position.y;
        distance = abs(distance);
        distanceY = abs(distanceY);
        if (distanceY >= 100.0f) {
            distance = 15000;
        }
        if ((entity->flags174 & 0x20) || (distance >= 290.0f && distanceY < 300.0f)) {
            fn_8001EB18(entity, 5);
        } else if (distance >= 330.0f) {
            if (entity->flag7D0 == 0) {
                fn_800FE8C0(entity, 1, 0xB);
            } else if (distanceY < 300.0f && distance < 160.0f) {
                fn_800FE8D8(entity, 1, 2, 0, 2);
            } else if (distance >= 650.0f) {
                fn_800FE8D8(entity, 1, 2, 0, 1);
            } else {
                fn_800FE8D8(entity, 1, 2, 0, 0);
            }
        } else if (entity->valueA4 > 90.0f) {
            distance = sqrtf(fn_800E90A4(&entity->transform.position, &player->transform.position));
            if (distance <= 290.0f) {
                fn_8001EB18(entity, 3);
            }
        }
        break;
    }
}
