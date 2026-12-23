#include "game.h"
#include "game_entity.h"

typedef struct PartModel {
    u32 type;
    s32 value4;
    s32 id;
    s32 valueC;
    f32 value10;
    s32 flag;
    GameVec3 position;
    s32 value24;
    u8 value28;
    u8 group;
    u8 pad2A[2];
} PartModel;

s32 fn_80117E48(s16 id);
GameEntity *fn_800F4578(PartModel *model, s32 extraSize, void *table);
void fn_800F4974(GameEntity *entity);

/* Fills a model description from its arguments, creates the entity for it and passes that to
   fn_800F4974, which runs its handler. */
GameEntity *fn_800F47C8(s32 type, s32 value4, s32 id, s32 valueC, f32 value10, s32 flag, f32 x, f32 y, f32 z,
                        s32 value24, u8 group)
{
    PartModel model = { type, value4, id, valueC, value10, flag, { x, y, z }, value24, 0, group };
    GameEntity *entity;

    entity = fn_800F4578(&model, fn_80117E48(id), lbl_803381B0->padCA4);
    fn_800F4974(entity);
    return entity;
}

/* The same without the handler call. */
GameEntity *fn_800F48A4(s32 type, s32 value4, s32 id, s32 valueC, f32 value10, s32 flag, f32 x, f32 y, f32 z,
                        s32 value24, u8 group)
{
    PartModel model = { type, value4, id, valueC, value10, flag, { x, y, z }, value24, 0, group };

    return fn_800F4578(&model, fn_80117E48(id), lbl_803381B0->padCA4);
}
