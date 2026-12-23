#include "game.h"
#include "game_entity.h"

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
int fn_800E36CC(void* object);
int fn_80129E1C(GameEntity* entity, int sound, int b);
void fn_800FE808(GameEntity* entity, f32 speed, f32 angle);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
void fn_800FE8D8(GameEntity* entity, int a, int b, int c, int d);

/* Scripted entrance: walks in, turns, waits, slides off-screen and drops back to the ground */
void fn_80011DC0(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    int step = entity->state92;
    f32 frame = lbl_803381B0->value52484;
    f32 turn;

    switch ((u8)step) {
    case 0:
        entity->flags8C &= ~0x8000;
        entity->flags7A8 = (entity->flags7A8 & ~1) | 0x14;
        entity->angle2EC = 1.5707964f;
        entity->transform.rotation.y = 1.5707964f;
        entity->state92 = step + 1;
        entity->state93 = 1;
        fn_800E348C(entity, 9, 0, 4, 3);
    case 1:
        if (fn_800E36CC(entity) != 0) {
            entity->state92++;
        }
        break;
    case 2:
        switch (entity->state93) {
        case 0:
            fn_800E348C(entity, 0x13, 0, 0x11, 2);
            fn_80129E1C(entity, 0xC, 0);
            break;
        case 1:
            fn_800E348C(entity, 0xA, 0, 5, 1);
            break;
        }
        entity->valueA4 = 0.0f;
        entity->valueA8 = 21.0f;
        entity->state92++;
    case 3:
        fn_800E36CC(entity);
        fn_800FE808(entity, entity->valueA8 * frame, entity->transform.rotation.y);
        entity->valueA4 += frame;
        entity->valueA8 -= frame;
        if (entity->valueA4 >= 30.0f || entity->valueA8 <= 0.0f) {
            entity->state92++;
        }
        break;
    case 4:
        switch (entity->state93) {
        case 0:
            fn_800E348C(entity, 0x14, 0, 0x10, 4);
            break;
        case 1:
            fn_800E348C(entity, 0xB, 0, 0, 6);
            break;
        }
        entity->state92++;
    case 5:
        if (fn_800E36CC(entity) != 0) {
            entity->state92++;
        }
        break;
    case 6:
        fn_800E348C(entity, 2, 0, 1, 4);
        entity->angle2EC = -1.5707964f;
        entity->state92++;
    case 7:
        fn_800E36CC(entity);
        turn = fn_800E93E8(entity->transform.rotation.y, entity->angle2EC, frame * 0.10471976f);
        entity->transform.rotation.y += turn;
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        if (ABS(turn) <= 0.0f) {
            entity->state92++;
        }
        break;
    case 8:
        fn_800E348C(entity, 8, 0, 1, 4);
        entity->state92++;
    case 9:
        fn_800E36CC(entity);
        if ((entity->valueA4 += frame) >= 108.0f) {
            entity->state92++;
        }
        break;
    case 10:
        fn_800E348C(entity, 2, 0, 1, 4);
        entity->transform.rotation.y = -1.5707964f;
        if (player->transform.position.z > entity->transform.position.z) {
            entity->angle2EC = 0.0f;
        } else {
            entity->angle2EC = 3.1415927f;
        }
        entity->state92++;
    case 11:
        fn_800E36CC(entity);
        fn_800FE808(entity, frame * 4.0f, entity->transform.rotation.y);
        if (entity->transform.position.x <= 0.0f) {
            entity->flags8C |= 0x9000;
            entity->flags7A8 |= 1;
            entity->flags7A8 &= ~4;
            entity->flags7A8 &= ~0x10;
            entity->state92++;
        }
        break;
    case 12:
        fn_800E36CC(entity);
        turn = fn_800E93E8(entity->transform.rotation.y, entity->angle2EC, frame * 0.10471976f);
        entity->transform.rotation.y += turn;
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        if (ABS(turn) <= 0.0f) {
            fn_800FE8D8(entity, 1, 1, 1, 0);
        }
        break;
    case 13:
        if (entity->value7EC <= frame * 5.0f) {
            fn_800E348C(entity, 4, 0, 0, 6);
            entity->state92 = 14;
        }
    case 14:
        fn_800E36CC(entity);
        fn_800FE808(entity, entity->valueA8 * frame, entity->transform.rotation.y);
        if (entity->transform.position.y <= entity->referenceY && entity->state7E7 == 0 &&
            entity->value7EC <= 0.0f) {
            entity->state92 = 6;
            break;
        }
        {
            f32 v = entity->value7EC;
            entity->value7EC = v + frame * (v > 0.0f ? 1.4f : 0.7f);
        }
        break;
    }
}
