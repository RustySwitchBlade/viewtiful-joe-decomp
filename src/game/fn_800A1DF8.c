#include "game.h"
#include "game_entity.h"

typedef struct HitRecord {
    u8 pad0[0x5C];
    u32 flags5C;
} HitRecord;

typedef struct HitTable {
    s32 id;
    GameVec3 offset;
    GameVec3 vector10;
    f32 value1C;
    f32 value20;
    f32 value24;
    s32 value28;
    s32 value2C;
    s8 value30;
    u32 value34;
} HitTable;

HitRecord *fn_800FE970(GameEntity *, GameEntity *, s32, GameVec3 *, f32, u32, s8);

/* Each time the type of the object, 0x141 to 0x149, differs from the one the entity remembers at 0xFB2, remembers it and,
   while bit 0x40000000 of flagsAA4 is set, calls fn_800FE970 with a value that depends on the type. Returns 2 without an
   object, 3 for any other type, else 0. */
s32 fn_800A1DF8(GameEntity *entity, GameWorldObject *object, s32 scale)
{
    HitTable hit = { -1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 30.0f, 0.0f, 0.0f, 1, 0xFF, 10, 0 };
    GameEntity *player = &lbl_802C6280;
    u32 flags = 0x10022000;

    if (object == NULL) {
        return 2;
    }
    if (object->type222 < 0x141 || object->type222 > 0x149) {
        return 3;
    }
    hit.value30 *= scale;
    if (object->type222 != *(u16 *)entity->padFB2) {
        if (object->type222 == 0x141) {
            hit.value1C = 60.0f;
        } else if (object->type222 == 0x142) {
            hit.value1C = 60.0f;
        } else if (object->type222 == 0x143) {
            hit.value1C = 65.0f;
        } else if (object->type222 == 0x144) {
            hit.value1C = 85.0f;
        } else if (object->type222 == 0x145) {
            hit.value1C = 100.0f;
        } else if (object->type222 == 0x146) {
            hit.value1C = 120.0f;
        } else if (object->type222 == 0x147) {
            hit.value1C = 120.0f;
        } else if (object->type222 == 0x149) {
            hit.value1C = 125.0f;
            flags = 0x10022800;
        }
        if (object->type222 == 0x14D) {
            return 1;
        }
        if (object->type222 <= 0x149 && (lbl_803381B0->flagsAA4 & 0x40000000)) {
            fn_800FE970(player, entity, 0, NULL, hit.value1C, flags, 10)->flags5C |= 8;
        }
        *(u16 *)entity->padFB2 = object->type222;
    }
    return 0;
}
