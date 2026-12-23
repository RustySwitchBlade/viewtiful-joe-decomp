#include "game.h"
#include "game_entity.h"

extern u8 lbl_802166D0[];
int fn_800A42C4(GameEntity* entity, u32 a, int b, u32 flags, int c);
int fn_80129E1C(GameEntity* entity, int sound, int b);
int fn_800E36CC(void* object);
GameWorldObject* fn_800C503C(int type, int a, u32 b, int c);
void fn_800FE808(GameEntity* entity, f32 speed, f32 angle);
void fn_800DD9A0(GameEntity* entity, const void* table);
void fn_800FE8C0(GameEntity* entity, int a, int b);
void fn_800FE8D8(GameEntity* entity, int a, int b, int c, int d);

/* Hops back, then dives at the player with a type-0x124 trail until it lands */
void fn_8003BF24(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    int landed = 0;
    f32 frame = lbl_803381B0->value52484 * entity->value9EC;
    GameWorldObject* object;
    u8* table;

    switch (entity->state92) {
    case 0:
        fn_800A42C4(entity, 6, 0, 0x10, 6);
        entity->state7E7 = 1;
        entity->value7EC = 14.0f;
        entity->speed7F0 = -5.0f;
        entity->flags7A8 &= ~0x20;
        entity->flags7E8 = 0x80000101;
        if (entity->transform.rotation.y <= 1.5707964f) {
            entity->flags7E8 |= 0x01000000;
        } else {
            entity->flags7E8 |= 0x02000000;
        }
        if (entity->transform.position.z < player->transform.position.z) {
            entity->transform.rotation.y = 0.0f;
        } else {
            entity->transform.rotation.y = 3.1415927f;
        }
        if (entity->state94 == 6) {
            fn_80129E1C(entity, 3, 1);
        } else if (entity->state94 == 0xA9 || entity->state94 == 4) {
            fn_80129E1C(entity, 0xA, 1);
        } else {
            fn_80129E1C(entity, 8, 1);
        }
        fn_80129E1C(entity, 0x29, 1);
        entity->flags7A8 |= 0x10;
        if (entity->state94 == 6 || entity->state94 == 0xC) {
            entity->flags7A8 |= 0x40;
        }
        entity->state92++;
        break;
    case 1:
        fn_800E36CC(entity);
        if (entity->value7EC > 0.0f) {
            entity->value7EC += frame * 1.4f;
        } else {
            entity->state92++;
        }
        fn_800FE808(entity, entity->speed7F0 * frame, entity->transform.rotation.y);
        break;
    case 2:
        if (entity->state94 != 6 || entity->state95 == 0) {
            entity->state93 = 0;
        }
        if (entity->state93 != 0) {
            entity->flagsA14 |= 0x80000;
            entity->flags7A8 &= ~0x10;
            fn_800FE8D8(entity, 1, 5, 1, 0);
            break;
        }
        fn_800A42C4(entity, 0x28, 0, 0, 2);
        entity->flags7A8 &= ~0x10;
        entity->offset268.z = 12.0f;
        object = fn_800C503C(0x124, 1, entity->value84, 0);
        if (object != NULL) {
            object->valueC4 = 0.9f;
            if (entity->transform.rotation.y > 1.5707964f) {
                object->flagsD0 |= 4;
            }
            object->vector74.x = 1.5707964f;
            object->position90.z = 2.0f;
        }
        if (entity->state94 == 6) {
            fn_80129E1C(entity, 0x1E, 1);
        } else if (entity->state94 == 0xC) {
            fn_80129E1C(entity, 7, 1);
        }
        entity->state92++;
    case 3:
        fn_800E36CC(entity);
        fn_800FE808(entity, entity->offset268.z * frame, entity->transform.rotation.y);
        table = lbl_802166D0;
        if (entity->state94 != 4 && !(entity->transform.rotation.y <= 0.0f)) {
            table[0x2E] = 0x10;
        } else {
            table[0x2E] = 0x13;
        }
        fn_800DD9A0(entity, table);
        if (entity->state94 == 6 || entity->state94 == 0xC) {
            if (entity->transform.position.y <= entity->referenceY && entity->state7E7 == 0 &&
                entity->value7EC <= 0.0f) {
                landed = 1;
            }
        } else if (entity->transform.position.y <= entity->referenceY) {
            landed = 1;
        }
        if (landed) {
            if (entity->state94 == 6 || entity->state94 == 0xC) {
                entity->flags7A8 &= ~0x40;
            }
            if (entity->state94 == 4) {
                fn_800FE8C0(entity, 1, 1);
            } else if (entity->state94 == 0xA9) {
                fn_800FE8C0(entity, 1, 0x19);
            } else {
                fn_800FE8C0(entity, 1, 0);
            }
            break;
        }
        entity->value7EC += frame * 1.4f;
        break;
    }
}
