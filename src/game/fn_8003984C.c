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

int fn_80129E1C(GameEntity* entity, int sound, int b);
int fn_800E36CC(void* object);
f32 fn_800E9358(const GameVec3* a, const GameVec3* b, f32 current, f32 maxStep);
int fn_800A42C4(GameEntity* entity, u32 a, int b, u32 flags, int c);
void fn_8003BCFC(GameEntity* entity);
void* fn_80129D10(int a, int b);
void fn_801208B0(void* handle);
void fn_80005378(int a, int b, f32 c);
void fn_8019C7CC(void* object);
void fn_800067D0(s8 group, u32 flag, const GameVec3* position, const GameVec3* rotation, const GameVec3* a,
                 const GameVec3* b, const GameVec3* c, int d);
GameWorldObject* fn_8003B420(const GameVec3* origin, int type);
void fn_800FE8C0(GameEntity* entity, int a, int b);
int fn_800DD9A0(GameEntity* entity, const void* table);
GameWorldObject* fn_8003B5FC(GameVec3* position, int size, int rangeX, int rangeY, int rangeZ, int type);

/* Grows the entity's two hit tables over time and emits particles from vector19C */
void fn_8003984C(GameEntity* entity) {
    f32 step = lbl_803381B0->value52484 * entity->value9EC;
    GameVec3 position;
    HitTable tables[2] = {
        { -1, { 0.0f, 100.0f, 0.0f }, { 0, 0, 0 }, { 40.0f, 40.0f, 40.0f }, 1, { 0, 0, 0xFF, 0 }, { 0xA, 0, 0, 0 }, 4 },
        { -1, { 0.0f, 40.0f, 0.0f }, { 0, 0, 0 }, { 40.0f, 40.0f, 40.0f }, 1, { 0, 0, 0xFF, 0 }, { 0xA, 0, 0, 0 }, 4 },
    };
    f32 scale;
    f32 size;

    switch (entity->mode9BA) {
    case 0:
        entity->value9E0 = 1.0f;
        entity->value9E4 = 0.06666667f;
        entity->mode9BA++;
        break;
    case 1:
        if (lbl_803381B0->flagsAA4 & 0x40000000) {
            if ((entity->value9E0 += entity->value9E4 * step) > 3.0f) {
                entity->value9E0 = 3.0f;
            }
        }
        scale = entity->value9E0 * 0.7;
        if (scale < 1.0f) {
            scale = 1.0f;
        }
        size = tables[0].scale.x * scale;
        tables[0].scale.z = size;
        tables[0].scale.y = size;
        tables[0].scale.x = size;
        tables[1].scale.z = size;
        tables[1].scale.y = size;
        tables[1].scale.x = size;
        fn_800DD9A0(entity, &tables[0]);
        fn_800DD9A0(entity, &tables[1]);
        position = entity->vector19C;
        position.y += 80.0f;
        fn_8003B5FC(&position, entity->value9E0 + 1.0f, 0x14, 0x64, 0x14, 0x248);
        break;
    }
}

/* Steps the entity through states 0-7 of state92, emitting particles on the way; the last state counts
   timerAC down and then calls fn_800FE8C0 */
void fn_80039A30(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484 * entity->value9EC;
    GameVec3 position;
    int reached = 0;
    HitTable tables[3] = {
        { -1, { 0.0f, 0.0f, 0.0f }, { 0, 0, 0 }, { 40.0f, 40.0f, 40.0f }, 1, { 0, 0, 0xFE, 0 }, { 0xA, 0, 0, 0 }, 4 },
        { -1, { 0.0f, 120.0f, 0.0f }, { 0, 0, 0 }, { 70.0f, 70.0f, 70.0f }, 1, { 0, 0, 0xFF, 0 }, { 0xA, 0, 0, 0 }, 0 },
        { -1, { 0.0f, 60.0f, 0.0f }, { 0, 0, 0 }, { 70.0f, 70.0f, 70.0f }, 1, { 0, 0, 0xFF, 0 }, { 0xA, 0, 0, 0 }, 0 },
    };
    f32 scale = 1.0f; /* matching aid: overwritten before use, but puts 1.0f first in the pool, as in the original */
    f32 size;
    int type;

    if (entity->state92 >= 1 && entity->state92 <= 5) {
        position = entity->vector19C;
        position.y += 40.0f;
        if (entity->state94 == 6) {
            type = 0x248;
        } else if (entity->state94 == 0xA9) {
            type = 0x34D;
        } else {
            type = 0x2F5;
        }
        if (entity->timerAC > 3.0f) {
            entity->timerAC = 3.0f;
        }
        if (entity->timerAC <= 0.0f) {
            entity->timerAC = 0.0f;
        }
        fn_8003B5FC(&position, entity->timerAC + 2.0f, 0x28, 0x3C, 0x28, type);
    }
    if (entity->state92 > 1) {
        entity->transform.rotation.y += fn_800E9358(&entity->transform.position, &player->transform.position,
                                                    entity->transform.rotation.y, 0.10471976f);
    }
    switch (entity->state92) {
    case 0:
        entity->flagsA14 |= 0x80100000;
        fn_800A42C4(entity, 0x2D, 0, 0x10, 0xA);
        entity->transform.rotation.y = -1.5707964f;
        entity->flagsA14 |= 0x400;
        entity->valueA8 = 0.0f;
        entity->timerAC = 0.0f;
        if (entity->flagsA14 & 0x200000) {
            entity->flagsA14 &= ~0x300000;
            entity->state92 = 2;
        } else {
            entity->state92++;
        }
        /* fallthrough */
    case 1:
        if (fn_800E36CC(entity)) {
            entity->state92++;
        }
        break;
    case 2:
        type = 0x80000002;
        entity->flags7A8 |= 0x10;
        entity->flagsA14 &= ~0x100000;
        if (entity->state94 == 6) {
            type = 4;
        }
        fn_800A42C4(entity, type, 0, 0x10, 0xA);
        entity->state7E7 = 1;
        if (entity->state94 == 6 || entity->state94 == 0xC) {
            entity->flags7A8 &= ~0x20;
        }
        if (entity->transform.position.y != entity->referenceY) {
            entity->value7EC = 13.0f;
        } else {
            entity->value7EC = 16.0f;
        }
        entity->valueA8 = 3.0f / (entity->value7EC / 0.39999998f);
        if (entity->state94 == 6) {
            fn_80129E1C(entity, 3, 1);
        } else {
            fn_80129E1C(entity, 8, 1);
        }
        fn_80129E1C(entity, 0x29, 1);
        entity->flags7E8 = 0x80000100;
        if (entity->state94 == 6 || entity->state94 == 0xC) {
            entity->flags7A8 |= 0x40;
        }
        entity->state92++;
        /* fallthrough */
    case 3:
        if ((entity->timerAC += entity->valueA8 * step) > 1.0f) {
            fn_800DD9A0(entity, &tables[1]);
            fn_800DD9A0(entity, &tables[2]);
        }
        fn_800E36CC(entity);
        if (entity->value7EC > 0.0f) {
            entity->value7EC += step * 1.4f;
        } else {
            entity->state92++;
        }
        break;
    case 4:
        entity->flags7A8 &= ~0x10;
        fn_800A42C4(entity, 0x35, 0, 0x10, 0xA);
        if (entity->state94 == 6) {
            fn_80129E1C(entity, 0x10, 1);
        } else {
            fn_80129E1C(entity, 9, 1);
        }
        entity->flagsA14 &= ~0x80000000;
        entity->timer9D8 = 60.0f;
        if (!(entity->flagsA14 & 0x10000000)) {
            fn_8003BCFC(entity);
            fn_80129D10(0, 0x40);
        }
        entity->state92++;
        break;
    case 5:
        fn_800E36CC(entity);
        if (entity->state94 == 6 || entity->state94 == 0xC) {
            if (entity->transform.position.y <= entity->referenceY && entity->state7E7 == 0) {
                reached = 1;
            }
        } else if (entity->transform.position.y <= entity->referenceY) {
            reached = 1;
        }
        if (reached) {
            if (entity->state94 == 6 || entity->state94 == 0xC) {
                entity->flags7A8 &= ~0x40;
            }
            entity->state92++;
            if (entity->handle800 != NULL) {
                fn_801208B0(entity->handle800);
                entity->handle800 = NULL;
            }
        } else {
            entity->value7EC -= step * 1.8f;
        }
        break;
    case 6:
        fn_800A42C4(entity, 0x36, 0, 0x10, 2);
        fn_80005378(2, 0x78, 5.0f);
        entity->timerAC = 120.0f;
        fn_8019C7CC(entity->owner1060);
        fn_80129D10(0, 0x96);
        fn_80129D10(0, 0x97);
        fn_80129E1C(entity, 0x3B, 1);
        entity->valueA8 = 0.125f;
        entity->timerB0 = 1.0f;
        entity->state92++;
        /* fallthrough */
    case 7:
        if (lbl_803381B0->flagsAA4 & 0x40000000) {
            if ((entity->timerB0 += entity->valueA8 * step) > 4.0f) {
                entity->timerB0 = 4.0f;
            }
        }
        if (entity->state94 == 6) {
            type = 0x248;
        } else if (entity->state94 == 0xA9) {
            type = 0x34D;
        } else {
            type = 0x2F5;
        }
        position = entity->position184;
        position.z += 120.0f;
        fn_800067D0(entity->group794, entity->flags8C & 0x80000, &position, &entity->transform.rotation, NULL, &position,
                    NULL, 0);
        scale = entity->timerB0 * 0.7;
        if (scale < 1.0f) {
            scale = 1.0f;
        }
        size = tables[0].scale.x * scale;
        tables[0].scale.z = size;
        tables[0].scale.y = size;
        tables[0].scale.x = size;
        tables[0].offset = position;
        tables[0].offset.y += 40.0f;
        fn_800DD9A0(entity, &tables[0]);
        tables[0].offset.y -= 80.0f;
        fn_800DD9A0(entity, &tables[0]);
        fn_8003B5FC(&position, entity->timerB0 + 3.0f, (s16)(entity->timerB0 * 30.0f),
                    (s16)(entity->timerB0 * 0.5f * 50.0f), (s16)(entity->timerB0 * 30.0f), type);
        position = entity->position184;
        position.z -= 120.0f;
        fn_800067D0(entity->group794, entity->flags8C & 0x80000, &position, &entity->transform.rotation, NULL, &position,
                    NULL, 0);
        tables[0].offset = position;
        tables[0].offset.y += 40.0f;
        fn_800DD9A0(entity, &tables[0]);
        tables[0].offset.y -= 80.0f;
        fn_800DD9A0(entity, &tables[0]);
        fn_8003B5FC(&position, entity->timerB0 + 3.0f, (s16)(entity->timerB0 * 30.0f),
                    (s16)(entity->timerB0 * 0.5f * 50.0f), (s16)(entity->timerB0 * 30.0f), type);
        fn_8003B420(&entity->vector19C, type);
        fn_800E36CC(entity);
        if ((entity->timerAC -= step) < 0.0f) {
            entity->timer9D8 = 0.0f;
            if (entity->state94 == 0xA9) {
                fn_800FE8C0(entity, 1, 0x19);
            } else {
                fn_800FE8C0(entity, 1, 0);
            }
        }
        break;
    }
}
