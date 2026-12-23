#include "game.h"
#include "game_entity.h"

typedef struct HitTable {
    s32 id;
    GameVec3 offset;
    u32 pad10[3];
    GameVec3 scale;
    u32 value28;
    u8 bytes2C[4];
    u8 bytes30[4];
    u32 value34;
} HitTable;

/* An eight-byte entry of lbl_80216820: fn_800FE6DC tests the animation frame against bytes 0 and 1, and
   fn_800FE664 starts animation move2. */
typedef struct GrabEntry {
    u8 frame0;
    u8 frame1;
    u8 move2;
    u8 byte3;
    u8 pad4;
    u8 sound5;
    u8 pad6;
    u8 sound7;
} GrabEntry;

extern GrabEntry lbl_80216820[];

int abs(int x);
int fn_80129E1C(GameEntity* entity, int sound, int b);
int fn_800E36CC(void* object);
f32 fn_800E9358(const GameVec3* a, const GameVec3* b, f32 current, f32 maxStep);
int fn_800A42C4(GameEntity* entity, u32 a, int b, u32 flags, int c);
void fn_8003BCFC(GameEntity* entity);
void* fn_80129D10(int a, int b);
void fn_800067D0(s8 group, u32 flag, const GameVec3* position, const GameVec3* rotation, const GameVec3* a,
                 const GameVec3* b, const GameVec3* c, int d);
void fn_800FE8C0(GameEntity* entity, int a, int b);
int fn_800DD9A0(GameEntity* entity, const void* table);
GameWorldObject* fn_8003B5FC(GameVec3* position, int size, int rangeX, int rangeY, int rangeZ, int type);
GameWorldObject* fn_800C503C(int type, int a, u32 b, int c);
GameWorldObject* fn_800C513C(int type, int a, const GameVec3* position);
void fn_800FE808(GameEntity* entity, f32 speed, f32 angle);
void fn_800FE664(GameEntity* entity, const GrabEntry* entry);
int fn_800FE6DC(GameEntity* entity, const GrabEntry* entry, int value);

/* Steps the entity through states 0-7 of state92: it turns towards the player, moves forward while slowing
   down, then plays entry 3 of lbl_80216820 with two hit tables until timerAC runs out */
void fn_8003A370(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484 * entity->value9EC;
    GameVec3 offset;
    GameVec3 position;
    HitTable tables[2] = {
        { -1, { 0.0f, 0.0f, 0.0f }, { 0, 0, 0 }, { 20.0f, 20.0f, 20.0f }, 1, { 0, 0, 0xFE, 0 }, { 0xA, 0, 0, 0 }, 0 },
        { -1, { 0.0f, -20.0f, 20.0f }, { 0, 0, 0 }, { 40.0f, 0.0f, 0.0f }, 0x801, { 0, 0, 0xB, 0xC }, { 0xA, 0, 0, 0 }, 0 },
    };
    f32 scale = 1.0f;
    GameWorldObject* object;
    HitTable* table;
    int distance;

    if (entity->state94 == 0xC) {
        scale = 0.8f;
    }
    switch (entity->state92) {
    case 0:
        entity->countFB4 = 0;
        if (entity->state94 == 6) {
            fn_800A42C4(entity, 0x36, 0, 0x10, 0xA);
            if (entity->state94 == 6) {
                fn_80129E1C(entity, 4, 1);
            }
            entity->flagsA14 |= 0x400;
            entity->timerAC = 50.0f;
            entity->flagsA14 |= 0x80100000;
            if (entity->flagsA14 & 0x200000) {
                entity->flagsA14 &= ~0x300000;
                entity->state92 = 2;
            } else {
                entity->state92++;
            }
        } else {
            entity->state92 = 2;
            entity->flagsA14 |= 0x80000000;
            break;
        }
        /* fallthrough */
    case 1:
        position = entity->vector19C;
        position.y += 30.0f;
        fn_8003B5FC(&position, 2, 0x28, 0x3C, 0x28, 0x248);
        fn_800E36CC(entity);
        entity->timerAC -= step;
        entity->transform.rotation.y += fn_800E9358(&entity->transform.position, &player->transform.position,
                                                    entity->transform.rotation.y, 0.10471976f);
        if (entity->timerAC < 0.0f) {
            entity->state92++;
            object = fn_800C503C(0x115, 1, entity->value84, 0);
            if (object != NULL) {
                object->position90.z = 2.0f;
            }
        }
        break;
    case 2:
        fn_800A42C4(entity, 2, 0, 5, 0xA);
        offset.x = 0.0f;
        offset.y = 60.0f;
        entity->transform.rotation.y += fn_800E9358(&entity->transform.position, &player->transform.position,
                                                    entity->transform.rotation.y, 0.10471976f);
        entity->offset268.z = scale * 10.0f;
        entity->flagsA14 &= ~0x100000;
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        if (entity->transform.rotation.y > 1.5707964f) {
            offset.z = 100.0f;
        } else {
            offset.z = -100.0f;
        }
        fn_800067D0(entity->group794, entity->flags8C & 0x80000, &entity->transform.position,
                    &entity->transform.rotation, &offset, &offset, NULL, 0);
        object = fn_800C513C(0x124, 1, &offset);
        if (object != NULL) {
            object->valueC4 = 0.9f;
            if (entity->transform.rotation.y > 1.5707964f) {
                object->flagsD0 |= 4;
            }
            object->position90.z = 2.0f;
        }
        entity->state92++;
        /* fallthrough */
    case 3:
        distance = entity->transform.position.z - player->transform.position.z;
        fn_800E36CC(entity);
        distance = abs(distance);
        entity->offset268.z -= step * 0.08f * scale;
        fn_800FE808(entity, entity->offset268.z * step, entity->transform.rotation.y);
        entity->transform.rotation.y += fn_800E9358(&entity->transform.position, &player->transform.position,
                                                    entity->transform.rotation.y, 0.20943952f);
        if (distance < 100 || entity->offset268.z < scale * 2.0f) {
            entity->state92++;
        }
        break;
    case 4:
        fn_800A42C4(entity, 1, 0, 0, 0xA);
        entity->timerAC = 5.0f;
        entity->state92++;
        /* fallthrough */
    case 5:
        fn_800E36CC(entity);
        if ((entity->timerAC -= step) < 0.0f) {
            entity->state92++;
            if (entity->state94 == 6) {
                fn_80129E1C(entity, 9, 1);
            } else {
                fn_80129E1C(entity, 0xB, 1);
            }
            fn_80129E1C(entity, 0x2D, 1);
        }
        break;
    case 6:
        if (entity->state94 == 6) {
            fn_800FE664(entity, &lbl_80216820[3]);
        } else {
            fn_800A42C4(entity, lbl_80216820[3].move2, 0, 0, lbl_80216820[3].byte3);
        }
        entity->timerAC = 20.0f;
        entity->value796 = 0;
        entity->offset268.z = 5.0f;
        entity->state92++;
        /* fallthrough */
    case 7:
        table = &tables[1];
        if (fn_800FE6DC(entity, &lbl_80216820[3], entity->value796)) {
            if (entity->state94 == 6) {
                if (entity->transform.rotation.y < 1.5707964f) {
                    table->bytes2C[2] = 0xB;
                } else {
                    table->bytes2C[2] = 7;
                }
            } else {
                table->bytes2C[2] = 0xB;
            }
            fn_800DD9A0(entity, table);
            position = entity->transform.position;
            if (entity->transform.rotation.y > 1.5707964f) {
                position.z -= 50.0f;
            } else {
                position.z += 50.0f;
            }
            fn_800067D0(entity->group794, entity->flags8C & 0x80000, &position, &entity->transform.rotation, NULL,
                        &position, NULL, 0);
            tables[0].offset = position;
            tables[0].offset.y += 40.0f;
            fn_800DD9A0(entity, &tables[0]);
        }
        if (entity->valueD4 <= 0x11) {
            fn_800E36CC(entity);
        }
        fn_800FE808(entity, entity->offset268.z * step, entity->transform.rotation.y);
        if ((entity->timerAC -= step) < 0.0f) {
            entity->flagsA14 &= ~0x80000000;
            fn_800FE8C0(entity, 1, 0);
        }
        break;
    }
    if (entity->state93 == 0 && !(entity->flagsA14 & 0x10000000) && entity->state92 > 2 &&
        ((entity->transform.rotation.y < 1.5707964f &&
          player->transform.position.z < entity->transform.position.z) ||
         (entity->transform.rotation.y > 1.5707964f &&
          player->transform.position.z > entity->transform.position.z)) &&
        entity->state1041 == 1) {
        entity->flagsA14 |= 0x4000;
        entity->timer9D8 = 240.0f;
        if ((s16)entity->value1050 != 0) {
            fn_80129D10(0, 0x40);
        }
        entity->flagsA14 &= ~0x80000000;
        fn_8003BCFC(entity);
        entity->flags7A8 &= ~0x10;
    }
}
