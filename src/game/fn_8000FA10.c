#include "game.h"
#include "game_entity.h"

int abs(int);
int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
int fn_800E36CC(void* object);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
void fn_80018CF0(GameEntity* entity, int a, int b);
void fn_800FE808(GameEntity* entity, f32 speed, f32 angle);
void fn_800FE8C0(GameEntity* entity, int a, int b);

/* Turns to face the player, waits, then jumps with fixed speeds and lands */
void fn_8000FA10(GameEntity* entity) {
    int variant = entity->flags98 & 3;
    int animOffset = variant * 3;
    int animSpeed = variant + 4;
    f32 frame = lbl_803381B0->value52484;
    GameEntity* player = &lbl_802C6280;
    f32 turn;
    f32 jump;

    switch (entity->state92) {
    case 0:
        if (player->transform.position.z > entity->transform.position.z) {
            entity->angle2EC = 0.0f;
        } else {
            entity->angle2EC = 3.1415927f;
        }
        entity->state92++;
    case 1:
        fn_800E36CC(entity);
        turn = fn_800E93E8(entity->transform.rotation.y, entity->angle2EC, frame * 0.15707964f);
        entity->transform.rotation.y += turn;
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        if (turn <= 0.0f) {
            entity->state92++;
        }
        break;
    case 2:
        if (entity->state94 == 8 || entity->state94 == 0x81) {
            fn_800E348C(entity, 0x44, animOffset, 1, 8);
        } else if (entity->state94 == 0x14) {
            fn_800E348C(entity, 0x77, animOffset, 1, 4);
        } else if (entity->state94 == 0 || entity->state94 == 0xC2 || entity->state94 == 0xC3) {
            if (entity->state95 == 2) {
                fn_800E348C(entity, 0x74, animOffset, 1, 0xC);
                fn_80018CF0(entity, 1, 1);
            } else {
                fn_800E348C(entity, 8, animOffset, 1, 8);
            }
        } else {
            fn_800E348C(entity, 8, animOffset, 1, 8);
        }
        player->count28E6++;
        entity->state92++;
    case 3:
        fn_800E36CC(entity);
        if ((entity->valueA4 -= frame) <= 0.0f) {
            entity->state92++;
        }
        break;
    case 4:
        fn_800E348C(entity, 3, 0, 0, animSpeed);
        entity->state7E7 = 1;
        if (entity->transform.rotation.y < 1.5707964f) {
            entity->transform.rotation.y = 0.0f;
        } else {
            entity->transform.rotation.y = 3.1415927f;
        }
        if (entity->state93 != 1) {
            jump = 0.15f;
            jump += 0.95f;
            entity->value7EC = jump * 16.0f;
            entity->speed7F0 = 2.8f;
        } else {
            jump = 0.15f;
            jump += 0.95f;
            entity->value7EC = jump * 16.0f;
        }
        entity->flags7E8 = 0x80000100;
        if (entity->transform.rotation.y <= 1.5707964f) {
            entity->flags7E8 |= 0x02000000;
        } else {
            entity->flags7E8 |= 0x01000000;
        }
        entity->state92++;
    case 5:
        if (entity->value7EC <= frame * 5.0f) {
            fn_800E348C(entity, 4, 0, 0, 6);
            entity->state92 = 6;
        }
    case 6:
        fn_800E36CC(entity);
        fn_800FE808(entity, entity->speed7F0 * frame, entity->transform.rotation.y);
        if (entity->transform.position.y <= entity->referenceY && entity->state7E7 == 0 &&
            entity->value7EC <= 0.0f) {
            if (entity->transform.position.y > entity->referenceY + 20.0f) {
                entity->state7E7 |= 1;
            }
            if (entity->transform.position.y > entity->referenceY + 20.0f && entity->state7E7 == 0) {
                fn_800FE8C0(entity, 1, 8);
            } else if (entity->value1042 != 0) {
                fn_800FE8C0(entity, 1, 0);
            } else {
                fn_800FE8C0(entity, 1, 1);
            }
            break;
        }
        if (entity->value7EC > 0.0f) {
            entity->value7EC += frame * 1.4f;
        } else {
            entity->value7EC += frame * 0.7f;
            if (entity->state93 != 1) {
                entity->speed7F0 = 3.7333333f;
            }
        }
        break;
    }
}

f32 fn_800E9358(const GameVec3* a, const GameVec3* b, f32 current, f32 maxStep);
f32 fn_800E9F74(f32 value, int mode);
void fn_800133F8(GameEntity* entity, int flag);

/* Turns toward the player; after a delay, or when far away in z, picks the next state by the z distance */
void fn_8000FEE0(GameEntity* entity) {
    f32 frame = lbl_803381B0->value52484;
    f32 step = frame * 10.0f;
    GameEntity* player = &lbl_802C6280;
    int distance;

    switch (entity->state92) {
    case 0:
        fn_800E348C(entity, 7, 0, 0, 3);
        entity->valueA4 = 0.0f;
        if (entity->timer1052 <= 0) {
            entity->timer1052 = 600;
        }
        entity->value1050 = 12000;
        entity->flags8C |= 0x8000;
        entity->value7D1++;
        entity->state92++;
    case 1:
        if (fn_800E36CC(entity)) {
            fn_800133F8(entity, 0);
            break;
        }
        entity->transform.rotation.y += fn_800E9358(&entity->transform.position, &player->transform.position,
                                                    entity->transform.rotation.y, frame * 0.10471976f * 2.0f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        distance = (int)(entity->transform.position.z - player->transform.position.z);
        entity->valueA4 = fn_800E9F74(entity->valueA4 + frame, 2);
        distance = abs(distance);
        if (entity->valueA4 >= 40.0f || distance >= 270.0f) {
            entity->state830 = 0;
            if (distance <= entity->scale80 * 120.00001f) {
                if (entity->state94 == 0x81) {
                    fn_800FE8C0(entity, 1, 13);
                } else {
                    fn_800133F8(entity, 0);
                }
            } else {
                fn_800FE8C0(entity, 1, 1);
            }
        }
        entity->timer1052 -= (int)step;
        if (entity->timer1052 <= 0) {
            fn_800133F8(entity, 0);
        }
        break;
    }
}
