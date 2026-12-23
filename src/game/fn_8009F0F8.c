#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct SpawnEntry {
    u16 id;
    u8 pad2[0x12];
    s32 size14;
} SpawnEntry;

typedef struct SpawnList {
    s32 count;
    u8 pad4[4];
    SpawnEntry *entries;
} SpawnList;

typedef struct Spawn {
    s32 kind;
    u8 pad4[4];
    s32 id;
    u8 padC[0x14 - 0xC];
    u32 area;
    u8 pad18[0x28 - 0x18];
    u8 group;
} Spawn;

typedef struct BitsWork {
    u8 pad0[0xAF0];
    u32 areaBits[8];
} BitsWork;

GameEntity *fn_8019C478(u8 type, s32 kind);
u8 *fn_800E2DF8(s32, s32);
s32 fn_801A4FD4(GameEntity *entity, Spawn *spawn, s32 extraSize, SpawnEntry *entry, s32);
void fn_8019C5C0(GameEntity *entity);

GameEntity *fn_8009F0F8(Spawn *spawn, s32 extraSize, SpawnList *list)
{
    GameEntity *entity;
    u8 *block;
    s16 i = 0;
    s32 result;

    if (spawn->area != 0xFF &&
        (((BitsWork *)lbl_803381B0)->areaBits[spawn->area >> 5] & (0x80000000 >> (spawn->area & 31)))) {
        return NULL;
    }
    if (list != NULL) {
        for (i = 0; i < list->count; i++) {
            if (spawn->id == list->entries[i].id) {
                break;
            }
        }
        if (i >= list->count) {
            return NULL;
        }
    }
    entity = fn_8019C478(*((u8 *)spawn + 0xB), spawn->kind);
    if (entity != NULL) {
        block = fn_800E2DF8(0x21, list->entries[i].size14);
        AT(u8 *, entity, 0x77C) = block;
        if (block == NULL) {
            goto fail;
        }
        result = fn_801A4FD4(entity, spawn, extraSize, &list->entries[i], AT(s32, block, 0xC));
        AT(u8, entity, 0x831) = spawn->group;
        ((u32 *)((u8 *)entity + 0x7F8))[spawn->group >> 5] |= 0x80000000 >> (spawn->group & 31);
        if (result + 31 < 0) {
        fail:
            fn_8019C5C0(entity);
            return NULL;
        }
    }
    return entity;
}
