#include "game.h"
#include "game_entity.h"

GameEntity *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
GameEntity *fn_8009F4E8(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);

/* One 0x18-byte record of the lists fn_80154008 walks. */
typedef struct SpawnRecord {
    f32 limit0; /* fn_80154008 handles the record once the target's z is above this */
    u32 type;
    f32 x;
    f32 y;
    f32 z; /* relative to the target */
    u8 param14;
    u8 param15;
} SpawnRecord;

typedef struct SpawnScript {
    u8 pad0[0x9C];
    u16 count9C;
    u8 pad9E[0xD8 - 0x9E];
    GameEntity *targetD8;
} SpawnScript;

/* Steps the script's counter and returns it in the high half of a word, plus `low`. */
static inline s32 nextNumber(SpawnScript *script, s32 low)
{
    return (++script->count9C << 16) + low;
}

/* Creates the entity, or the five entities, that one record describes. */
s32 fn_801542B8(SpawnRecord *record, SpawnScript *script)
{
    GameEntity *target = script->targetD8;
    GameEntity *entity;
    s16 i;

    switch (record->type) {
    case 0x16:
        if (record->param14 == 1) {
            for (i = 0; i < 5; i++) {
                entity = fn_8009F3C4(-1, 0x6B707, record->type, i + nextNumber(script, 0x10), 0xFF, 3.1415927f,
                                     record->x, record->y, target->position184.z + record->z + (f32)(i * 100), 0x202,
                                     record->param15, 0);
                if (entity != NULL) {
                    entity->offset268.x = 7.0f;
                    entity->offset268.y = entity->position184.z;
                }
            }
        } else {
            for (i = 0; i < 5; i++) {
                entity = fn_8009F3C4(-1, 0x6B707, record->type, i + nextNumber(script, 0x20), 0xFF, 3.1415927f,
                                     record->x, record->y, target->position184.z + record->z + (f32)(i * 100), 0x202,
                                     record->param15, 0);
                if (entity != NULL) {
                    entity->value7C4 = 0.0f;
                    entity->value7C8 = entity->position184.y;
                    entity->value7CC = entity->position184.z - record->z - 300.0f;
                    entity->offset268.x = 7.0f;
                    entity->offset268.y = entity->position184.z;
                }
            }
        }
        break;
    case 0x15:
        for (i = 0; i < 5; i++) {
            fn_8009F3C4(-1, 0x6B707, record->type, i + nextNumber(script, 2), 0xFF, 3.1415927f, record->x,
                        record->y, target->position184.z + record->z, 0x100501, record->param15, 0);
        }
        break;
    case 0x10:
        for (i = 0; i < 5; i++) {
            fn_8009F3C4(-1, 0x6B707, record->type, i + nextNumber(script, 3), 0xFF, 3.1415927f, record->x,
                        record->y, target->position184.z + record->z, 0x100501, record->param15, 0);
        }
        break;
    case 0xAE:
        if (record->param14 & 0x80) {
            fn_8009F4E8(-1, 0x6B707, 0xAE, (record->param14 & 0x7F) | (++script->count9C << 16), 0xFF, 0.0f, record->x,
                        record->y, target->position184.z - record->z, 0x100501, record->param15, 0);
        } else {
            fn_8009F4E8(-1, 0x6B707, 0xAE, (record->param14 & 0x7F) | (++script->count9C << 16), 0xFF, 3.1415927f,
                        record->x, record->y, target->position184.z + record->z, 0x100501, record->param15, 0);
        }
        break;
    case 9:
        fn_8009F3C4(-1, 0x6B707, 9, record->param14 | (++script->count9C << 16), 0xFF, 3.1415927f, record->x, record->y,
                    target->position184.z + record->z, 0x100501, record->param15, 0);
        break;
    case 0xBE:
        fn_8009F3C4(-1, 0x6B707, 0xBE, ++script->count9C << 16, 0xFF, 3.1415927f, record->x, record->y,
                    target->position184.z + record->z, 0x100501, 0xFF, 0);
        break;
    }
    return 1;
}
