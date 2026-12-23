#include "game.h"

typedef struct HitDef {
    s32 id;
    GameVec3 position;
    u8 pad10[0x1C - 0x10];
    f32 radius;
    u8 pad20[0x28 - 0x20];
    u32 flags;
    u8 pad2C[0x30 - 0x2C];
    s8 power;
    u8 pad31[3];
    u32 value34;
} HitDef;

typedef struct HitRecord {
    u8 pad0[0x5C];
    u32 flags5C;
} HitRecord;

HitRecord *fn_800FE970(GameEntity *, GameEntity *, s32, GameVec3 *, f32, u32, s8);

/* Submits a hit record made from def, without bit 0 of its flags. The result is used without a NULL check, although
   fn_800DD9A0 can return NULL. */
HitRecord *fn_800DDB4C(GameEntity *entity, HitDef *def)
{
    HitRecord *hit = fn_800FE970(&lbl_802C6280, entity, 0, &def->position, def->radius, def->flags & ~1, def->power);

    hit->flags5C = def->value34;
    return hit;
}
