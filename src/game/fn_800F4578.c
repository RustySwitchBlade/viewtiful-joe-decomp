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
    u32 type;
    u8 pad4[4];
    union {
        s32 id;
        u8 bytes[4];
    } key;
    u8 padC[8];
    u32 flag;
} PartModel;

typedef struct Resource {
    u8 pad0[0xC];
    void *data;
} Resource;

GameEntity *fn_8019C6E8(s32 kind, u32 type);
Resource *fn_800E2DF8(s32 flags, u32 size);
s32 fn_801A4FD4(GameEntity *entity, PartModel *model, s32 extraSize, PartEntry *entry, void *buffer);
void fn_8019C7CC(GameEntity *entity);

GameEntity *fn_800F4578(PartModel *model, s32 extraSize, PartTable *table)
{
    GameEntity *entity;
    Resource *resource;
    u32 *bits;
    s16 i = 0;

    if (model->flag != 0xFF) {
        bits = (u32 *)((u8 *)lbl_803381B0 + 0xAF0);
        if (*(u32 *)((u8 *)bits + ((model->flag >> 5) << 2)) & (0x80000000 >> (model->flag & 31))) {
            return NULL;
        }
    }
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
    entity = fn_8019C6E8(model->key.bytes[3], model->type);
    if (entity != NULL) {
        resource = fn_800E2DF8(0x81, table->entries[i].size14);
        *(Resource **)((u8 *)entity + 0x77C) = resource;
        if (resource == NULL) {
            goto fail;
        }
        if (fn_801A4FD4(entity, model, extraSize, &table->entries[i], resource->data) + 31 < 0) {
        fail:
            fn_8019C7CC(entity);
            return NULL;
        }
    }
    return entity;
}
