#include "game.h"
#include "game_entity.h"

typedef struct AttackBox {
    u8 pad0[0x1C];
    GameVec3 size;
    u8 pad28[0x2E - 0x28];
    u8 part2E;
    u8 pad2F[0x38 - 0x2F];
} AttackBox;

extern AttackBox lbl_802162E0[];
int fn_800A42C4(GameEntity* entity, u32 a, int b, u32 flags, int c);
int fn_80129E1C(GameEntity* entity, int sound, int b);
int fn_800E36CC(void* object);
GameWorldObject* fn_800C503C(int type, int a, u32 b, int c);
f32 fn_800E9358(const GameVec3* a, const GameVec3* b, f32 current, f32 maxStep);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
f32 fn_80032E68(GameEntity* entity);
void fn_800FE808(GameEntity* entity, f32 speed, f32 angle);
void fn_800DD9A0(GameEntity* entity, const void* table);
void fn_800FE8C0(GameEntity* entity, int a, int b);

/* Leaps back, then homes in on the player with a doubled attack box until it lands */
void fn_8003C398(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    f32 frame = lbl_803381B0->value52484 * entity->value9EC;
    GameWorldObject* object;
    AttackBox box;
    AttackBox* pbox;

    switch (entity->state92) {
    case 0:
        fn_800A42C4(entity, 6, 0, 0x10, 6);
        entity->state7E7 = 1;
        entity->flags7A8 = (entity->flags7A8 | 0x10) & ~1;
        entity->value7EC = 12.0f;
        entity->speed7F0 = 12.0f;
        entity->flags7E8 = 0x80000101;
        if (entity->transform.rotation.y <= 1.5707964f) {
            entity->flags7E8 |= 0x01000000;
        } else {
            entity->flags7E8 |= 0x02000000;
        }
        if (entity->transform.rotation.y < 1.5707964f) {
            entity->transform.rotation.y = 0.0f;
        } else {
            entity->transform.rotation.y = 3.1415927f;
        }
        if (entity->state94 == 6) {
            fn_80129E1C(entity, 3, 1);
        } else if (entity->state94 == 4) {
            fn_80129E1C(entity, 0xA, 1);
        } else {
            fn_80129E1C(entity, 8, 1);
        }
        fn_80129E1C(entity, 0x29, 1);
        entity->state92++;
        break;
    case 1:
        fn_800E36CC(entity);
        if (entity->value7EC > 0.0f) {
            entity->value7EC += frame * 1.4f;
        } else {
            entity->state92++;
        }
        if (entity->transform.rotation.y < 1.5707964f) {
            entity->transform.position.z -= frame * 2.0f;
        } else {
            entity->transform.position.z += frame * 2.0f;
        }
        entity->transform.position.x -= entity->speed7F0 * frame;
        break;
    case 2:
        fn_800A42C4(entity, 0x2A, 0, 1, 2);
        entity->flags7A8 |= 0x10;
        entity->flags8C &= ~0x8000;
        entity->offset268.z = frame * 13.0f;
        object = fn_800C503C(0x124, 1, entity->value84, 0);
        if (entity->state94 != 4) {
            entity->transform.rotation.y += fn_800E9358(&entity->transform.position, &player->transform.position,
                                                        entity->transform.rotation.y, 1.5707964f);
        } else {
            entity->transform.rotation.y += fn_800E93E8(entity->transform.rotation.y, fn_80032E68(entity), 1.5707964f);
        }
        if (entity->state94 == 6) {
            fn_80129E1C(entity, 0x1E, 1);
        } else {
            fn_80129E1C(entity, 7, 1);
        }
        if (object != NULL) {
            object->valueC4 = 0.9f;
            if (entity->state94 != 4 && entity->transform.rotation.y > 1.5707964f) {
                object->flagsD0 |= 4;
            }
            object->vector74.x = 1.5707964f;
            object->position90.z = 2.0f;
        }
        entity->state92++;
    case 3:
        fn_800E36CC(entity);
        fn_800FE808(entity, entity->offset268.z * frame, entity->transform.rotation.y);
        if (entity->state94 != 4) {
            entity->transform.rotation.y += fn_800E9358(&entity->transform.position, &player->transform.position,
                                                        entity->transform.rotation.y, 0.10471976f);
        } else {
            entity->transform.rotation.y += fn_800E93E8(entity->transform.rotation.y, fn_80032E68(entity), 0.10471976f);
        }
        entity->value7EC += frame * 1.7f;
        box = lbl_802162E0[18];
        pbox = &box;
        pbox->size.y = (pbox->size.z = pbox->size.x * 2.0f);
        pbox->size.x = pbox->size.z;
        if (entity->angle2EC == 0.0f) {
            pbox->part2E = 0x13;
        } else {
            pbox->part2E = 0x10;
        }
        fn_800DD9A0(entity, pbox);
        if (entity->transform.position.y <= entity->referenceY) {
            entity->flags8C |= 0x8000;
            entity->flags7A8 = (entity->flags7A8 | 1) & ~0x10;
            if (entity->state94 != 4) {
                fn_800FE8C0(entity, 1, 0);
            } else {
                fn_800FE8C0(entity, 1, 1);
            }
        }
        break;
    }
}
