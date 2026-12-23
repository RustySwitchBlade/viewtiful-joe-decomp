#include "game.h"
#include "game_entity.h"

int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
int fn_800E36CC(void* object);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
void fn_800FE808(GameEntity* entity, f32 speed, f32 angle);
void fn_800A26D0(GameEntity* entity);
void fn_800FE8C0(GameEntity* entity, int a, int b);

/* Walks toward the player, then jumps at them and lands */
void fn_800101AC(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    u16 variant = entity->flags98;
    int animType = variant & 7;
    int animSpeed = (variant & 3) + 3;
    f32 frame = lbl_803381B0->value52484;
    int distance;

    switch (entity->state92) {
    case 0:
        fn_800E348C(entity, 2, 0, 1, 2);
        entity->flags8C = (entity->flags8C | 0x100000) & ~0x8000;
        entity->valueA4 = 0.0f;
        entity->state92++;
    case 1:
        fn_800E36CC(entity);
        if (player->transform.position.z > entity->transform.position.z) {
            entity->angle2EC = 3.1415927f;
        } else {
            entity->angle2EC = 0.0f;
        }
        entity->transform.rotation.y += fn_800E93E8(entity->transform.rotation.y, entity->angle2EC, frame * 0.20943952f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        fn_800FE808(entity, frame * 4.0f, entity->transform.rotation.y);
        entity->valueA4 += frame;
        distance = (int)(entity->transform.position.z - player->transform.position.z);
        distance = distance < 0 ? -distance : distance;
        if (entity->valueA4 >= 120.0f || distance >= 300.0f || (entity->flags174 & 0x20)) {
            entity->state92++;
        }
        break;
    case 2:
        fn_800E348C(entity, 3, animType, 0x10, animSpeed);
        entity->state7E7 = 1;
        entity->value7EC = 12.0f;
        entity->flags7E8 = 0x80000100;
        if (entity->transform.rotation.y <= 1.5707964f) {
            entity->flags7E8 |= 0x02000000;
        } else {
            entity->flags7E8 |= 0x01000000;
        }
        if (entity->transform.rotation.y < 1.5707964f) {
            entity->transform.rotation.y = 0.0f;
        } else {
            entity->transform.rotation.y = 3.1415927f;
        }
        if (entity->state1041 == 2) {
            fn_800A26D0(entity);
        }
        entity->state92++;
    case 3:
        fn_800E36CC(entity);
        if (entity->transform.position.y <= entity->referenceY && entity->state7E7 == 0 &&
            entity->value7EC <= 0.0f) {
            entity->flags8C &= ~0x100000;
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
            *((u8*)entity + 0x9A) = 9;
            entity->flags8C = (entity->flags8C & ~0x100000) | 0x8000;
            entity->timerB0 = 0.0f;
            entity->value7EC = 0.0f;
            entity->flags7E8 = 0;
            entity->state7E7 = 0;
            fn_800FE8C0(entity, 1, 1);
        }
        break;
    }
}


int fn_80129E1C(GameEntity* entity, int sound, int b);
void fn_80018CF0(GameEntity* entity, int a, int b);

/* Turns to face the player, waits, then leaps a height-scaled distance and lands */
void fn_800105C0(GameEntity* entity) {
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
            fn_80129E1C(entity, 0x42, 0);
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
            jump = entity->heightA50 - entity->transform.position.y;
            jump -= 250.0f;
            if (jump < 0.0f) {
                jump = 0.0f;
            }
            jump /= 50.0f;
            jump = jump * 0.15f + 0.95f;
            if (jump > 1.3f) {
                jump = 1.3f;
            }
            entity->value7EC = jump * 16.0f;
            entity->speed7F0 = 2.8f;
        } else {
            jump = entity->heightA94 - entity->transform.position.y;
            jump -= 250.0f;
            if (jump < 0.0f) {
                jump = 0.0f;
            }
            jump /= 50.0f;
            jump = jump * 0.15f + 0.95f;
            if (jump > 1.3f) {
                jump = 1.3f;
            }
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

/* Turns to face the player, waits a slot-based delay, then hops back and lands */
void fn_80010B38(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    f32 frame = lbl_803381B0->value52484;
    f32 turn;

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
        entity->angle7B0 = entity->transform.position.y;
        break;
    case 2:
        if (entity->state94 == 8 || entity->state94 == 0x81) {
            fn_800E348C(entity, 0x44, 0, 1, 4);
        } else {
            fn_800E348C(entity, 8, 0, 1, 4);
        }
        entity->valueA4 = (int)(player->count28E6 * 16 + 8);
        player->count28E6++;
        entity->state92++;
    case 3:
        fn_800E36CC(entity);
        if ((entity->valueA4 -= frame) <= 0.0f) {
            entity->state92++;
            if ((entity->flags2FC & 0xFF000000) != 0x7F000000) {
                fn_800FE8C0(entity, 1, 1);
            }
        }
        break;
    case 4:
        fn_800E348C(entity, 3, 0, 0x80000000, 4);
        entity->flags7A8 |= 0x40;
        entity->state7E7 = 1;
        if (entity->transform.rotation.y < 1.5707964f) {
            entity->transform.rotation.y = 0.0f;
        } else {
            entity->transform.rotation.y = 3.1415927f;
        }
        entity->value7EC = 6.2999997f;
        entity->speed7F0 = 0.0f;
        entity->flags7E8 = 0x80000000;
        if (entity->transform.rotation.y <= 1.5707964f) {
            entity->flags7E8 |= 0x02000000;
        } else {
            entity->flags7E8 |= 0x01000000;
        }
        entity->state92++;
        break;
    case 5:
        if (entity->value7EC <= frame * 5.0f) {
            fn_800E348C(entity, 4, 0, 0, 2);
            entity->state92 = 6;
        }
    case 6:
        fn_800E36CC(entity);
        if (entity->transform.position.y <= entity->referenceY && entity->state7E7 == 0 &&
            entity->value7EC <= 0.0f) {
            fn_800FE8C0(entity, 1, 1);
            break;
        }
        {
            f32 v = entity->value7EC;
            entity->value7EC = v + frame * (v > 0.0f ? 1.4f : 0.7f);
        }
        break;
    }
    if (entity->angle7B0 - 70.0f >= entity->transform.position.y) {
        entity->flags7A8 &= ~0x40;
    }
}
