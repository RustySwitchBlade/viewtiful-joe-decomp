#include "game.h"
#include "game_entity.h"

/* Fields GameEntity does not name yet. */
typedef struct EntityExtra {
    u8 pad0[0x9E];
    s16 value9E;
    u8 padA0[0xA2 - 0xA0];
    s16 valueA2;
    u8 padA4[0x2F8 - 0xA4];
    u32 flags2F8;
} EntityExtra;
#define EXTRA(e) ((EntityExtra*)(e))

extern u8 lbl_80214F44[];
int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
int fn_800E36CC(void* object);
int fn_80129E1C(GameEntity* entity, int sound, int b);
u32 fn_8019D630(void);
void fn_8002316C(GameEntity* entity, int type);
void fn_800A23F8(GameEntity* entity, void (*callback)(GameEntity*, int), int a, int b, f32 c);
GameEntity* fn_8009F3C4(int a, int type, int b, int c, int d, f32 rotationY, f32 x, f32 y, f32 z, int e, u8 f, u8 group);
void fn_800EA618(void* link, GameEntity* entity, int mode);
void fn_800FE808(GameEntity* entity, f32 speed, f32 angle);
f32 fn_800E9F74(f32 value, int mode);
void fn_800DD9A0(GameEntity* entity, const void* table);
struct HitRecord* fn_800FE970(GameEntity* target, GameEntity* entity, s32 bone, GameVec3* offset,
                              f32 radius, u32 flags, s8 power);
void fn_800E9668(GameTransform* transform, const GameVec3* offset);
void fn_800A26D0(GameEntity* entity);
void fn_800FE8D8(GameEntity* entity, int a, int b, int c, int d);

/* Dive attack: drops from above, then sweeps back and forth across the player's depth line
   (state 5-10 loop, counted down by valueA2), dropping 0x16B017 objects every 8 frames. */
void fn_800200EC(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    f32 frame = lbl_803381B0->value52484;
    GameEntity* child;
    f32 target;
    GameVec3 offset;

    switch (entity->state92) {
    case 0:
        fn_800E348C(entity, 2, 0, 1, 6);
        if (entity->transform.position.z < entity->value7CC) {
            entity->transform.rotation.y = 0.0f;
        } else {
            entity->transform.rotation.y = 3.1415927f;
        }
        entity->flags8C &= ~0x8000;
        entity->valueA4 = 48.0f;
        entity->angle7B0 = 24.0f;
        entity->value7B4 = 0.0f;
        entity->value7D7 = 1;
        entity->transform.rotation.x = 0.0f;
        entity->count7D4 = 1;
        fn_80129E1C(entity, 1, 1);
        switch ((int)(fn_8019D630() & 3)) {
        case 0:
            fn_80129E1C(entity, 9, 1);
            break;
        case 1:
            fn_80129E1C(entity, 0x13, 1);
            break;
        case 2:
            fn_80129E1C(entity, 0x14, 1);
            break;
        case 3:
            fn_80129E1C(entity, 9, 1);
            break;
        }
        fn_800A23F8(entity, fn_8002316C, 0x2EE0, 0, 5.0f);
        entity->flags7A8 |= 0x1000;
        fn_80129E1C(entity, 0x19, 1);
        lbl_803381B0->value1BC8 = 0.0f;
        lbl_803381B0->flagsA78 &= ~0x800000;
        lbl_803381B0->value1BA8 = 0.0f;
        lbl_803381B0->value1BB4 = 0.0f;
        entity->flag7D0 = 0;
        entity->state92++;
    case 1:
        if (fn_800E36CC(entity) != 0) {
            entity->state92++;
        }
        break;
    case 2:
        fn_800E348C(entity, 3, 0, 1, 0);
        entity->state92++;
    case 3:
    case 4:
        if ((entity->angle7B0 -= frame * 0.7f) < 0.0f) {
            entity->angle7B0 = 0.0f;
        }
        if ((entity->transform.position.y -= entity->angle7B0 * frame) < entity->value7C8 + 5.0f) {
            entity->angle7B0 = 0.0f;
        }
        if ((entity->value7B4 += frame * 2.0f) > 22.0f) {
            entity->value7B4 = 22.0f;
        }
        if (entity->state92 != 4) {
            if ((entity->transform.rotation.x -= 0.09817477f) < -1.0f) {
                fn_800E348C(entity, 0x14, 0, 0x11, 4);
                lbl_803381B0->flagsAAC |= 0x04000000;
                child = fn_8009F3C4(-1, 0x12B017, 0x8B, 0, 0xFF, 3.1415927f, 0.0f, -60.0f, 0.0f, 2, entity->value831,
                                    entity->group794);
                if (child != NULL) {
                    fn_800EA618(&child->unk250, entity, 1);
                }
                entity->transform.position.y -= frame * 46.0f;
                fn_800FE808(entity, frame * -50.0f, entity->transform.rotation.y);
                entity->transform.rotation.x = 0.0f;
                entity->state92++;
            }
        }
        fn_800FE808(entity, entity->value7B4 * frame, entity->transform.rotation.y);
        fn_800E36CC(entity);
        if (entity->state92 == 4) {
            if ((entity->timerAC += frame) >= 8.0f) {
                fn_8009F3C4(-1, 0x16B017, entity->state94 == 0xB2 ? 0xE5 : 0x94, 0, 0xFF, entity->transform.rotation.y,
                            entity->value25C, entity->value260, entity->value264, 2, entity->value831,
                            entity->group794);
                entity->timerAC = 0.0f;
            }
        }
        entity->valueA4 = fn_800E9F74(entity->valueA4 - frame, 2);
        if ((EXTRA(entity)->flags2F8 & 0xFF0000) == 0xFF0000 || entity->valueA4 <= 0.0f) {
            EXTRA(entity)->valueA2 = 2;
            entity->state92 = 5;
        }
        if (entity->flags174 & 0x20) {
            entity->transform.position.y += frame * 8.0f;
        }
        fn_800DD9A0(entity, lbl_80214F44);
        offset.x = 0.0f;
        offset.y = 70.0f;
        offset.z = 0.0f;
        fn_800FE970(player, entity, 1, &offset, 60.0f, 0x20007000, 10);
        break;
    case 5:
        fn_800E348C(entity, 0x15, 0, 0x10, 4);
        fn_80129E1C(entity, (fn_8019D630() & 3) + 0x1F, 1);
        entity->flags7A8 &= ~1;
        entity->transform.rotation.x = 0.0f;
        entity->state92++;
    case 6:
        target = entity->value7C8 + 5.0f;
        if (entity->transform.position.y < target) {
            if ((entity->transform.position.y += frame * 9.0f) > target) {
                entity->transform.position.y = target;
            }
        } else if (entity->transform.position.y > target) {
            if ((entity->transform.position.y -= frame * 9.0f) < target) {
                entity->transform.position.y = target;
            }
        }
        if (entity->transform.position.y < entity->referenceY) {
            entity->transform.position.y = entity->referenceY;
        }
        if (fn_800E36CC(entity) != 0) {
            entity->flags7A8 |= 1;
            entity->state92++;
        }
        fn_800E9668(&entity->transform, &entity->offset268);
        break;
    case 7:
        fn_800E348C(entity, 0x14, 0, 0x411, 0);
        fn_80129E1C(entity, 1, 1);
        if (entity->transform.rotation.y == 3.1415927f) {
            entity->transform.rotation.y = 0.0f;
        } else {
            entity->transform.rotation.y = 3.1415927f;
        }
        entity->flags8C |= 0x800000;
        entity->valueA4 = 120.0f;
        if (entity->transform.position.z < entity->value7CC) {
            EXTRA(entity)->value9E = 0;
        } else {
            EXTRA(entity)->value9E = 1;
        }
        entity->timerAC = 0.0f;
        entity->state92++;
    case 8:
    case 9:
        fn_800E36CC(entity);
        if ((entity->timerAC += frame) >= 8.0f) {
            fn_8009F3C4(-1, 0x16B017, entity->state94 == 0xB2 ? 0xE5 : 0x94, 0, 0xFF, entity->transform.rotation.y,
                        entity->value25C, entity->value260, entity->value264, 2, entity->value831, entity->group794);
            entity->timerAC = 0.0f;
        }
        if (entity->state92 == 8) {
            entity->state92++;
        } else {
            entity->flags8C &= ~0x800000;
        }
        if ((EXTRA(entity)->flags2F8 & 0xFF0000) == 0xFF0000) {
            if (EXTRA(entity)->valueA2 != 0) {
                entity->state92 = 5;
            } else {
                entity->state92 = 0xB;
            }
            EXTRA(entity)->valueA2--;
        }
        if (entity->flags174 & 0x20) {
            entity->transform.position.y += frame * 8.0f;
        }
        fn_800FE808(entity, frame * 22.0f, entity->transform.rotation.y);
        if ((entity->valueA4 = fn_800E9F74(entity->valueA4 - frame, 2)) <= 0.0f ||
            (EXTRA(entity)->value9E != 0 ? entity->transform.position.z < entity->value7CC
                                         : entity->transform.position.z >= entity->value7CC)) {
            entity->valueA4 = 26.0f;
            entity->state92++;
        }
        fn_800DD9A0(entity, lbl_80214F44);
        offset.x = 0.0f;
        offset.y = 70.0f;
        offset.z = 0.0f;
        fn_800FE970(player, entity, 1, &offset, 60.0f, 0x20007000, 10);
        break;
    case 10:
        fn_800E36CC(entity);
        fn_800FE808(entity, frame * 22.0f, entity->transform.rotation.y);
        if ((entity->timerAC += frame) >= 8.0f) {
            fn_8009F3C4(-1, 0x16B017, entity->state94 == 0xB2 ? 0xE5 : 0x94, 0, 0xFF, entity->transform.rotation.y,
                        entity->value25C, entity->value260, entity->value264, 2, entity->value831, entity->group794);
            entity->timerAC = 0.0f;
        }
        if ((entity->valueA4 = fn_800E9F74(entity->valueA4 - frame, 2)) <= 0.0f) {
            if (EXTRA(entity)->valueA2 != 0) {
                entity->state92 = 5;
            } else {
                entity->state92 = 0xB;
            }
            EXTRA(entity)->valueA2--;
        }
        fn_800DD9A0(entity, lbl_80214F44);
        offset.x = 0.0f;
        offset.y = 70.0f;
        offset.z = 0.0f;
        fn_800FE970(player, entity, 1, &offset, 80.0f, 0x20007000, 10);
        break;
    case 11:
        fn_800E348C(entity, 6, 0, 0x11, 2);
        entity->value7D7 = 0;
        entity->count7D4 = 1;
        entity->flags8C |= 0x8000;
        entity->valueA4 = 20.0f;
        lbl_803381B0->flagsAAC &= ~0x04000000;
        if (entity->state1041 == 1) {
            fn_800A26D0(entity);
        }
        entity->flags7A8 &= ~0x1000;
        entity->state92++;
    case 12:
        fn_800FE808(entity, entity->valueA4 * frame, entity->transform.rotation.y);
        entity->valueA4 = fn_800E9F74(entity->valueA4 - frame, 2);
        if (fn_800E36CC(entity) != 0) {
            entity->transform.rotation.x = 0.0f;
            fn_800FE8D8(entity, 2, 2, 8, 0);
        }
        break;
    }
}
