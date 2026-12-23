#include "game.h"

/* The fields of a drawn entity that this function reads. */
typedef struct DrawEntity {
    GameTransform transform;
    f32 value78;
    u8 pad7C[0x194 - 0x7C];
    f32 angle194;
    u8 pad198[0x250 - 0x198];
    struct DrawEntity *owner250;
    u8 pad254[0x2CA - 0x254];
    s16 value2CA;
} DrawEntity;

typedef struct LightRecord {
    u32 flags0;
    GameVec3 offset;
    u8 pad10[0x18 - 0x10];
    f32 angle18;
} LightRecord;

void PSMTXMultVec(GameMatrix m, GameVec3 *in, GameVec3 *out);
void fn_800F8B00(GameMatrix m, void *, s32, GameVec3 *rotation, s32, s32);

/*
 * When the record's bit 0 is set: scales its offset by value2CA times value78 (at least 1) of the entity or its owner,
 * and transforms it with the matrix that fn_800F8B00 builds from a rotation about y.
 */
void fn_800E0830(DrawEntity *entity, LightRecord *record, GameVec3 *out)
{
    GameVec3 offset;
    GameVec3 rotation;
    GameMatrix matrix;
    DrawEntity *owner;
    f32 size;
    s16 scale;

    if (!(record->flags0 & 1)) return;
    owner = entity->owner250;
    if (owner != NULL) {
        size = owner->value78;
        if (size < 1.0f) size = 1.0f;
        scale = owner->value2CA * size;
    } else {
        size = entity->value78;
        if (size < 1.0f) size = 1.0f;
        scale = entity->value2CA * size;
    }
    offset.x = record->offset.x * scale;
    offset.y = (record->offset.y + -32.0f) * scale;
    offset.z = record->offset.z * scale;
    if (lbl_803381B0->flagsA70 & 1) offset.y = record->offset.y * scale;
    rotation.x = 0.0f;
    rotation.y = 0.0f;
    rotation.z = 0.0f;
    if (!(lbl_803381B0->flagsA70 & 0x2000)) rotation.y = entity->transform.rotation.y - entity->angle194;
    rotation.y += record->angle18;
    fn_800F8B00(matrix, (u8 *)lbl_803381B0 + 0x4E1BC, 0, &rotation, 0, 0);
    PSMTXMultVec(matrix, &offset, out);
}
