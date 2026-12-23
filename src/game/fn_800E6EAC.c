#include "game.h"

/* The arguments fn_800E6D78 creates an entity from. */
typedef struct PartModel {
    s32 value0;
    s32 value4;
    s32 id;
    s32 valueC;
    f32 value10;
    s32 value14;
    GameVec3 vector18;
    s32 value24;
    u8 value28;
    u8 value29;
    u8 value2A;
    u8 value2B;
} PartModel;

typedef struct PartTable {
    s32 count;
    u8 pad4[4];
    void *entries;
} PartTable;

/* The field of Game this function uses. */
typedef struct PartGame {
    u8 pad0[0xCBC];
    PartTable partsCBC;
} PartGame;

#define GAME ((PartGame *)lbl_803381B0)

s32 fn_80117EB4(s16 id);
GameEntity *fn_800E6D78(PartModel *model, s32 extraSize, PartTable *table, GameEntity *parent);

/* Passes its arguments to fn_800E6D78 in a PartModel, with the size fn_80117EB4 finds for the id. */
GameEntity *fn_800E6EAC(s32 value0, s32 value4, s32 id, s32 valueC, f32 value10, s32 value14, f32 x, f32 y, f32 z,
                        GameEntity *parent) {
    PartModel model = {value0, value4, id, valueC, value10, value14, {x, y, z}, 0, 0, 0, 0, 0};

    return fn_800E6D78(&model, fn_80117EB4(id), &GAME->partsCBC, parent);
}
