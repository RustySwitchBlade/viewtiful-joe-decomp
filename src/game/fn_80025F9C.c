#include "game.h"
#include "game_entity.h"

extern u8 lbl_802152F8[];
extern u8 lbl_802153A0[];
int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
int fn_80129E1C(GameEntity* entity, int sound, int b);
int fn_800E36CC(void* object);
u8 fn_8019D630(void);
f32 fn_8019D704(void);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
f32 fn_800E9358(const GameVec3* a, const GameVec3* b, f32 current, f32 maxStep);
int fn_800E95A8(const GameTransform* a, const GameTransform* b);
/* The interleaved parameter order reproduces the original argument setup. */
GameEntity* fn_8009F3C4(f32 rot, f32 x, f32 y, int a, int type, int b, int c, int d, f32 z, int e, u8 f, u8 group);
GameWorldObject* fn_800C503C(int type, int a, u32 b, int c);
void fn_800A26D0(GameEntity* entity);
void fn_800A1B68(GameEntity* entity);
void fn_800DD9A0(GameEntity* entity, const void* table);
void fn_800EA618(void* link, GameEntity* entity, int mode);
void fn_800FE808(GameEntity* entity, f32 speed, f32 angle);
void fn_800FE8C0(GameEntity* entity, int a, int b);
int abs(int value);

void fn_80025F9C(GameEntity* entity) {
    u8 step = entity->state92;
    f32 frame = lbl_803381B0->value52484;
    GameWorldObject* object;

    entity->value7EC = frame * 0.45f;
    switch (step) {
    case 0:
        fn_800E348C(entity, 0x18, 0, 5, 9);
        fn_80129E1C(entity, 9, 0);
        if (entity->timer7DC <= 0.0f) {
            entity->timer7DC = 180.0f;
        }
        entity->value796 = step;
        entity->toggle7D2 = step;
        entity->state92++;
    case 1:
        if (fn_800E36CC(entity) != 0) {
            if (entity->flags174 & 0x80) {
                object = fn_800C503C(0x23C, 1, entity->value84, 4);
                if (object != NULL) {
                    object->flagsD0 |= 0x2000;
                    object->position90.z = 2.5f;
                    object->vector58.y = 2.0f;
                    object->value9C = 0.1f;
                    if (entity->transform.rotation.x > 1.5707964f) {
                        object->vector58.z = -5.0f;
                    } else {
                        object->vector58.z = 5.0f;
                    }
                    if (entity->state93 & 1) {
                        object->flagsD0 |= 4;
                    }
                }
            }
            fn_80129E1C(entity, 9, 0);
        }
        if ((entity->timer7DC -= frame) <= 0.0f) {
            fn_800A26D0(entity);
            fn_800A1B68(entity);
            entity->timer7DC = 0.0f;
            entity->flags7A8 &= ~0x100;
            fn_800FE8C0(entity, 1, 0);
        }
        entity->value7EC = frame * 0.45f;
        break;
    }
}

/* Turns to angle 0 or pi by the player's z, then when valueF4 is 68 spawns six helpers; state93 picks their kind */
void fn_80026184(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    f32 frame = lbl_803381B0->value52484;
    GameEntity* helper;
    f32 turn;
    int distance;
    u32 i;
    u32 random;
    u32 base;

    switch (entity->state92) {
    case 0:
        if (player->transform.position.z > entity->transform.position.z) {
            entity->angle2EC = 0.0f;
        } else {
            entity->angle2EC = 3.1415927f;
        }
        if (!((entity->transform.rotation.y >= 1.5707964f && entity->angle2EC == 0.0f) ||
              (entity->transform.rotation.y < 1.5707964f && entity->angle2EC == 3.1415927f))) {
            goto turned;
        }
        if (fn_8019D630() & 1) {
            fn_80129E1C(entity, 0x16, 0);
        } else {
            fn_80129E1C(entity, 0x1B, 0);
        }
        fn_800E348C(entity, 4, 0, 0, 4);
        entity->state7E7 = 1;
        entity->value7EC = 8.0f;
        entity->speed7F0 = 0.0f;
        entity->flags7E8 = 0x80000100;
        if (entity->transform.rotation.y <= 1.5707964f) {
            entity->flags7E8 = 0x82000100;
        } else {
            entity->flags7E8 = 0x81000100;
        }
        entity->state830 = 0xF0;
        entity->value796 = 0;
        entity->value7CC = 0.0f;
        entity->state92++;
    case 1:
        if (entity->value7EC <= frame * 5.0f) {
            fn_800E348C(entity, 5, 0, 0, 4);
            entity->state92++;
        }
    case 2:
        fn_800E36CC(entity);
        turn = fn_800E93E8(entity->transform.rotation.y, entity->angle2EC, frame * 0.31415927f);
        entity->transform.rotation.y += turn;
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        if (turn == 0.0f && entity->transform.position.y <= entity->referenceY && entity->state7E7 == 0 &&
            entity->value7EC <= 0.0f) {
            fn_80129E1C(entity, 0x17, 0);
            entity->state92 = 3;
            break;
        }
        /* Both arms are the same: the original compares and then ignores the result. */
        if (entity->value7EC > 0.0f) {
            entity->value7EC += frame * 1.4f;
        } else {
            entity->value7EC += frame * 1.4f;
        }
        break;
    case 3:
    turned:
        fn_800E348C(entity, 0x10, 0, 0, 3);
        fn_80129E1C(entity, 0x18, 0);
        entity->transform.rotation.y = entity->angle2EC;
        entity->state92 = 4;
    case 4:
        entity->value7EC = frame * 1.8f;
        if (fn_800E36CC(entity) != 0) {
            entity->state830 = 0;
            fn_800FE8C0(entity, 1, 0);
            break;
        }
        if (entity->valueF4 >= 68.0f) {
            fn_800DD9A0(entity, lbl_802152F8);
        }
        if (entity->valueF4 == 68.0f) {
            if (entity->flags174 & 0x80) {
                entity->state93 = fn_8019D630() & 1;
            } else {
                entity->state93 = 2;
            }
            for (i = 0; i <= 5; i++) {
                switch (entity->state93) {
                case 0:
                    helper = fn_8009F3C4(0.0f, entity->transform.position.x, entity->transform.position.y + 115.0f, -1,
                                         0x6B707, 0x16, 0, 0xFF, entity->transform.position.z, 2, 0xFF,
                                         entity->group794);
                    if (helper != NULL) {
                        helper->value7C4 = 0.0f;
                        helper->value7C8 = (fn_8019D630() & 3) + i;
                        if (entity->transform.rotation.y < 1.5707964f) {
                            helper->value7CC = (fn_8019D630() & 7) + 10;
                        } else {
                            helper->value7CC = -((fn_8019D630() & 7) + 10);
                        }
                    }
                    break;
                case 1:
                    helper = fn_8009F3C4(entity->transform.rotation.y, entity->transform.position.x,
                                         entity->transform.position.y + 115.0f, -1, 0x6B707, 0x15, 1, 0xFF,
                                         entity->transform.position.z, 2, 0xFF, entity->group794);
                    if (helper != NULL) {
                        helper->target7B8.x = 0.0f;
                        helper->target7B8.y = fn_8019D704() * (i + 8);
                        if (helper->target7B8.y < -6.0f) {
                            helper->target7B8.y = -6.0f;
                        }
                        if (helper->target7B8.y > 6.0f) {
                            helper->target7B8.y = 6.0f;
                        }
                        /* Matching aid: two locals keep i + 0x14 a separate addition. */
                        random = fn_8019D630() & 0xF;
                        base = i + 0x14;
                        helper->target7B8.z = random + base;
                    }
                    break;
                case 2:
                default:
                    helper = fn_8009F3C4(entity->transform.rotation.y, entity->transform.position.x,
                                         entity->transform.position.y + 115.0f, -1, 0x6B707, i + 0xC8, 1, 0xFF,
                                         entity->transform.position.z, 2, 0xFF, entity->group794);
                    if (helper != NULL) {
                        distance = entity->transform.position.z - player->transform.position.z;
                        distance = abs(distance);
                        if (distance <= 500.0f) {
                            helper->value7EC = (fn_8019D630() & 0xF) + 3.0f;
                            helper->speed7F0 = (fn_8019D630() & 7) + 4.0f;
                        } else if (distance <= 1000.0f) {
                            helper->value7EC = (fn_8019D630() & 0xF) + 6.0f;
                            helper->speed7F0 = (fn_8019D630() & 7) + 7.0f;
                        } else {
                            helper->value7EC = (fn_8019D630() & 0xF) + 9.0f;
                            helper->speed7F0 = (fn_8019D630() & 7) + 10.0f;
                        }
                        helper->referenceY = entity->referenceY;
                    }
                    break;
                }
            }
        }
        break;
    }
}

/* Turns to the player, spawns two linked helpers, pushes a near player the way it faces, then chooses a follow-up */
void fn_80026920(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    f32 frame = lbl_803381B0->value52484;
    int voice = fn_8019D630() & 3;
    GameEntity* helper;
    u32 i;
    f32 dz;

    entity->value7EC = frame * 0.45f;
    switch (entity->state92) {
    case 0:
        fn_800E348C(entity, 0x11, 0, 0, 3);
        entity->flags7A8 &= ~0x10;
        entity->state830 = 0xF0;
        if (entity->transform.rotation.y < 1.5707964f) {
            entity->transform.rotation.y = 0.0f;
        } else {
            entity->transform.rotation.y = 3.1415927f;
        }
        entity->flags178 |= 0x200;
        entity->value796 = 0;
        entity->value7CC = 0.0f;
        entity->state92++;
    case 1:
        entity->transform.rotation.y += fn_800E9358(&entity->transform.position, &player->transform.position,
                                                    entity->transform.rotation.y, frame * 0.41887903f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        if (fn_800E36CC(entity) != 0) {
            entity->state92++;
        }
        break;
    case 2:
        fn_800E348C(entity, 0x12, 0, 1, 1);
        switch (voice) {
        case 0:
            fn_80129E1C(entity, 0x1F, 0);
            break;
        case 1:
            fn_80129E1C(entity, 0x20, 0);
            break;
        case 2:
            fn_80129E1C(entity, 0x21, 0);
            break;
        case 3:
            fn_80129E1C(entity, 0x22, 0);
            break;
        }
        if (entity->flags174 & 0x80) {
            fn_80129E1C(entity, 0x19, 0);
            for (i = 0; i <= 1; i++) {
                helper = fn_8009F3C4(0.0f, 0.0f, 0.0f, -1, 0x6B707, 0xCE, i, 0xFF, 0.0f, 2, 0xFF, entity->group794);
                if (helper != NULL) {
                    helper->flags8C &= ~0x40000;
                    helper->flag7D0 = entity->kind90;
                    helper->value7D1 = entity->state91;
                    helper->toggle7D2 = entity->state92;
                    helper->value7D3 = entity->state93;
                    fn_800EA618((u8*)helper + 0x250, entity, 6);
                }
            }
        } else {
            for (i = 0; i <= 1; i++) {
                helper = fn_8009F3C4(0.0f, 0.0f, 0.0f, -1, 0x6B707, 0xEA, i, 0xFF, 0.0f, 2, 0xFF, entity->group794);
                if (helper != NULL) {
                    helper->flags8C &= ~0x40000;
                    helper->flag7D0 = entity->kind90;
                    helper->value7D1 = entity->state91;
                    helper->toggle7D2 = entity->state92;
                    helper->value7D3 = entity->state93;
                    fn_800EA618((u8*)helper + 0x250, entity, 6);
                }
            }
        }
        entity->state93 = 0;
        entity->flags7A8 &= ~0x10;
        entity->state92++;
    case 3:
        entity->transform.rotation.y += fn_800E9358(&entity->transform.position, &player->transform.position,
                                                    entity->transform.rotation.y, frame * 0.41887903f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        if (fn_800E36CC(entity) != 0) {
            if (entity->state93 > 3) {
                entity->state92++;
            } else {
                entity->state93++;
            }
        } else {
            fn_800DD9A0(entity, lbl_802153A0);
        }
        if ((entity->flags174 & 0x80) && fn_800E95A8(&entity->transform, &player->transform) != 0) {
            dz = entity->transform.position.z - player->transform.position.z;
            if (dz < 0.0f) {
                dz = -dz;
            }
            if (dz <= 400.0f && entity->transform.position.y - 150.0f <= player->transform.position.y &&
                player->transform.position.y <= entity->transform.position.y + 250.0f) {
                fn_800FE808(player, frame * 6.0f, entity->transform.rotation.y);
            }
        }
        break;
    case 4:
        fn_800E348C(entity, 0x13, 0, 0, 1);
        entity->state830 = 0;
        entity->flags178 &= ~0x200;
        entity->state92++;
    case 5:
        if (fn_800E36CC(entity) != 0) {
            if (entity->value7D7 > 0x18) {
                fn_800FE8C0(entity, 1, 9);
            } else if (entity->flag7D5 != 0) {
                if ((s32)lbl_803381B0->flagsA90 < 0) {
                    if (entity->value7D1 < (fn_8019D630() & 3) + 2) {
                        fn_800FE8C0(entity, 1, 9);
                    } else {
                        fn_800FE8C0(entity, 1, 3);
                    }
                } else {
                    fn_800FE8C0(entity, 1, 0xA);
                }
            } else if (entity->value7D1 >= (fn_8019D630() & 3) + 2) {
                fn_800FE8C0(entity, 1, 3);
            } else if ((s32)lbl_803381B0->flagsA90 < 0) {
                fn_800FE8C0(entity, 1, 4);
            } else {
                fn_800FE8C0(entity, 1, 7);
            }
        }
        break;
    }
}
