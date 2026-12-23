#include "game.h"

typedef struct PartEntry {
    u16 id;
    u8 pad2[0x12];
    u32 size14;
} PartEntry;

typedef struct PartTable {
    s32 count;
    u8 pad4[4];
    PartEntry *entries;
} PartTable;

typedef struct PartModel {
    u8 pad0[8];
    union {
        s32 id;
        u8 bytes[4];
    } key;
} PartModel;

typedef struct Resource {
    u8 pad0[0xC];
    void *data;
} Resource;

GameEntity *fn_8019C378(s32 kind, s32 slot);
Resource *fn_800E2DF8(s32 flags, u32 size);
s32 fn_801A4FD4(GameEntity *entity, PartModel *model, s32 extraSize, PartEntry *entry, void *buffer);
void fn_8019C444(GameEntity *entity);
void fn_800EA618(void *link, GameEntity *entity, int mode);

GameEntity *fn_800E6D78(PartModel *model, s32 extraSize, PartTable *table, GameEntity *parent)
{
    GameEntity *entity;
    Resource *resource;
    s16 i = 0;

    if (table != NULL) {
        for (i = 0; i < table->count; i++) {
            if (model->key.id == table->entries[i].id) {
                break;
            }
        }
        if (i >= table->count) {
            return NULL;
        }
    }
    if (parent->state97 == 1) {
        entity = fn_8019C378(model->key.bytes[3], 0);
    } else {
        entity = fn_8019C378(model->key.bytes[3], -1);
    }
    if (entity != NULL) {
        resource = fn_800E2DF8(0x201, table->entries[i].size14);
        *(Resource **)((u8 *)entity + 0x77C) = resource;
        if (resource == NULL) {
            goto fail;
        }
        {
            s32 result = fn_801A4FD4(entity, model, extraSize, &table->entries[i], resource->data) + 31;

            fn_800EA618(&entity->unk250, parent, 0);
            if (result < 0) {
            fail:
                fn_8019C444(entity);
                return NULL;
            }
        }
    }
    return entity;
}
