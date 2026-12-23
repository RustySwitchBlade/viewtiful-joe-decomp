#include "game.h"
#include "game_entity.h"

typedef struct HitResult {
    u8 pad0[0x3F];
    u8 value3F;
} HitResult;

extern f32 lbl_80214964[];
extern u8 lbl_80214C54[];

u32 fn_8019D630(void);
f32 sqrtf(f32 x);
f32 fn_800E90A4(const GameVec3* a, const GameVec3* b);
f32 fn_800E9358(const GameVec3* a, const GameVec3* b, f32 current, f32 maxStep);
int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
int fn_800E36CC(GameEntity* entity);
/* Floats first: this parameter order reproduces the original argument setup. */
GameEntity* fn_8009F3C4(f32 rot, f32 x, f32 y, f32 z, int a, int type, int b, int c, int d, int e, u8 f, u8 group);
GameWorldObject* fn_800C503C(int type, int a, u32 b, int c);
HitResult* fn_800DD9A0(GameEntity* entity, const void* table);
int fn_80129E1C(GameEntity* entity, int sound, int b);
void fn_800FE808(GameEntity* entity, f32 speed, f32 angle);
void fn_800FE8C0(GameEntity* entity, int a, int b);
void fn_80005378(int a, int b, f32 c);

/* Turns to face the player, leaves the ground with speeds chosen by state93, then on landing makes four
 * type-0x128 objects and picks the next state */
void fn_8001A168(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;
    GameWorldObject* object;
    HitResult* hit;
    f32 turn;
    f32 distance;
    int choice;

    switch (entity->state92) {
    case 0:
        fn_800E348C(entity, 1, 0, 5, 6);
        choice = fn_8019D630() & 3;
        if (choice == 1) {
            fn_80129E1C(entity, 5, 1);
        } else if (choice == 2) {
            fn_80129E1C(entity, 0x27, 1);
        } else {
            fn_80129E1C(entity, 0x28, 1);
        }
        entity->flags7A8 &= ~0x40;
        entity->state92++;
    case 1:
        fn_800E36CC(entity);
        turn = fn_800E9358(&entity->transform.position, &player->transform.position, entity->transform.rotation.y,
                           step * 0.09075712f);
        entity->transform.rotation.y += turn;
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        if (turn == 0.0f) {
            entity->state92++;
        }
        break;
    case 2:
        fn_800E348C(entity, 3, 0, 0, 6);
        entity->toggle7D2++;
        entity->state7E7 = 1;
        if (entity->transform.rotation.y < 1.5707964f) {
            entity->transform.rotation.y = 0.0f;
        } else {
            entity->transform.rotation.y = 3.1415927f;
        }
        switch (entity->state93) {
        case 0:
            entity->value7EC = 14.0f;
            distance = player->transform.position.z - entity->transform.position.z;
            if (distance < 0.0f) {
                distance = -distance;
            }
            entity->speed7F0 = distance / 80.0f;
            break;
        case 1:
            entity->value7EC = 20.0f;
            entity->speed7F0 = 4.3f;
            if (player->referenceY >= lbl_80214964[0]) {
                entity->value7EC *= 1.2f;
            }
            break;
        case 2:
            entity->value7EC = 20.0f;
            entity->speed7F0 = 0.6f;
            break;
        case 3:
            if (entity->transform.position.y >= 9500.0f) {
                entity->value7EC = 20.0f;
                entity->speed7F0 = -8.6f * 0.8f;
            } else {
                entity->value7EC = 24.0f;
                entity->speed7F0 = -8.6f;
            }
            break;
        case 4:
            if (entity->transform.position.y >= 9500.0f) {
                entity->value7EC = 20.0f;
                entity->speed7F0 = -8.6f * 0.8f;
            } else {
                entity->value7EC = 24.0f;
                entity->speed7F0 = 8.6f;
            }
            break;
        case 5:
            if (entity->transform.position.y >= 9500.0f) {
                entity->value7EC = 20.0f;
                entity->speed7F0 = -8.6f * 0.8f;
            } else {
                entity->value7EC = 24.0f;
                entity->speed7F0 = -8.6f;
            }
            break;
        case 6:
            if (entity->transform.position.y >= 9500.0f) {
                entity->value7EC = 20.0f;
                entity->speed7F0 = -8.6f * 0.8f;
            } else {
                entity->value7EC = 24.0f;
                entity->speed7F0 = 8.6f;
            }
            break;
        }
        entity->flags7E8 = 0x80000100;
        if (entity->transform.rotation.y <= 1.5707964f) {
            entity->flags7E8 |= 0x02000000;
        } else {
            entity->flags7E8 |= 0x01000000;
        }
        entity->angle7B0 = entity->referenceY;
        if (entity->state93 <= 2 && player->transform.position.y - entity->transform.position.y < 300.0f) {
            entity->flags7A8 |= 0x40;
        }
        entity->state92++;
    case 3:
        if (entity->value7EC <= step * 5.0f) {
            fn_800E348C(entity, 4, 0, 0, 6);
            fn_80129E1C(entity, 0x13, 1);
            entity->state92++;
        }
    case 4:
        fn_800E36CC(entity);
        if (entity->transform.position.y <= entity->referenceY && entity->state7E7 == 0 &&
            entity->value7EC <= 0.0f) {
            entity->flags7A8 &= ~0x40;
            entity->value260 = entity->referenceY;
            entity->transform.position.y = entity->referenceY;
            entity->flags7E8 = 0;
            entity->value7EC = 0.0f;
            entity->speed7F0 = 0.0f;
            entity->state7E7 = 0;
            entity->state92++;
        } else if (entity->value7EC > 0.0f) {
            entity->value7EC += step * 1.4f;
        } else {
            entity->value7EC += step * 1.1999999f;
            hit = fn_800DD9A0(entity, lbl_80214C54);
            if (entity->state94 == 0xB3 && hit != NULL) {
                hit->value3F <<= 1;
            }
        }
        fn_800FE808(entity, entity->speed7F0 * step, entity->transform.rotation.y);
        break;
    case 5:
        fn_800E348C(entity, 5, 0, 0, 4);
        fn_8009F3C4(0.0f, entity->transform.position.x, entity->transform.position.y, entity->transform.position.z,
                    -1, 0x162007, 0xBD, 0, 0xFF, 2, entity->value831, entity->group794);
        object = fn_800C503C(0x128, 1, entity->value84, 0xD);
        if (object != NULL) {
            object->flags10C = 0x01040100;
            object->position90.z = 1.5f;
            object->vector58.y = 0.5f;
            object->value9C = 0.04f;
            object->valueD4 = 50;
        }
        object = fn_800C503C(0x128, 1, entity->value84, 0xD);
        if (object != NULL) {
            object->flags10C = 0x01040100;
            object->position90.z = 1.5f;
            object->flagsD0 |= 4;
            object->vector58.y = -0.5f;
            object->value9C = 0.04f;
            object->valueD4 = 50;
        }
        object = fn_800C503C(0x128, 1, entity->value84, 0x10);
        if (object != NULL) {
            object->flags10C = 0x01040100;
            object->position90.z = 1.5f;
            object->vector58.y = 0.5f;
            object->value9C = 0.04f;
            object->valueD4 = 50;
        }
        object = fn_800C503C(0x128, 1, entity->value84, 0x10);
        if (object != NULL) {
            object->flags10C = 0x01040100;
            object->position90.z = 1.5f;
            object->flagsD0 |= 4;
            object->vector58.y = -0.5f;
            object->value9C = 0.04f;
            object->valueD4 = 50;
        }
        fn_80129E1C(entity, 0x14, 1);
        entity->valueA4 = 0.0f;
        entity->state92++;
    case 6:
        if (fn_800E36CC(entity) != 0) {
            distance = sqrtf(fn_800E90A4(&entity->transform.position, &player->transform.position));
            if (entity->state93 == 0xFF) {
                fn_800FE8C0(entity, 1, 4);
            } else if (entity->transform.position.y > entity->referenceY + 20.0f && entity->state7E7 == 0) {
                fn_800FE8C0(entity, 1, 0xC);
            } else if (entity->flag7D0 == 0) {
                if (distance >= 450.0f) {
                    if (entity->flag7D5 != 0) {
                        fn_800FE8C0(entity, 1, 7);
                    } else {
                        fn_800FE8C0(entity, 1, 6);
                    }
                    entity->flag7D5 = (entity->flag7D5 + 1) & 1;
                } else {
                    fn_800FE8C0(entity, 1, 0xB);
                }
            } else {
                fn_800FE8C0(entity, 1, 0);
            }
        }
        if ((entity->valueA4 += step) == 8.0f) {
            if (entity->state93 == 0xFF) {
                fn_80005378(1, 5, 8.0f);
            }
            if (entity->state93 == 0) {
                fn_80005378(1, 10, 10.0f);
            }
            if (entity->state93 == 1) {
                fn_80005378(1, 20, 15.0f);
            }
            if (entity->state93 == 3) {
                fn_80005378(1, 30, 25.0f);
            }
            if (entity->state93 == 4) {
                fn_80005378(1, 30, 25.0f);
            }
            if (entity->state93 == 5) {
                fn_80005378(1, 30, 25.0f);
            }
            if (entity->state93 == 6) {
                fn_80005378(1, 30, 25.0f);
            }
        }
        break;
    }
}
