#include "game.h"

typedef struct Face {
    u32 flags;
    s16 index4;
    s16 index6;
    s16 index8;
    u8 padA[0x18 - 0xA];
    f32 value18;
    GameVec3 center;
    u8 pad28[0x2C - 0x28];
    f32 radius;
    GameVec3 max;
    GameVec3 min;
} Face;

typedef struct FaceSet {
    s32 count;
    Face *faces;
    u8 pad8[0xC - 0x8];
    GameVec3 *vertices;
    GameVec3 center;
    f32 radius;
    u8 pad20[0x24 - 0x20];
    GameVec3 max;
    GameVec3 min;
    u8 pad3C[0x40 - 0x3C];
} FaceSet;

typedef struct FaceObject {
    u32 flags;
    u8 order4;
    u8 order5;
    u8 pad6[0x8 - 0x6];
    GameEntity *entity;
    u8 *valueC;
    u8 pad10[0x14 - 0x10];
    FaceSet set;
} FaceObject;

typedef struct Area {
    u32 flags;
    GameVec3 center;
    GameVec3 rotation;
    f32 radius;
    f32 height;
    u8 pad24[0x28 - 0x24];
    GameEntity *entity;
    u8 *value2C;
    u8 pad30[0x60 - 0x30];
} Area;

typedef struct World {
    u8 pad0[0x1C];
    FaceObject *objects;
    u8 pad20[0x50 - 0x20];
    s32 count;
    u8 pad54[0x4E1BC - 0x54];
    u8 value4E1BC[4];
} World;

#define WORLD ((World *)lbl_803381B0)

f32 sqrtf(f32 value);
double fabs(double value);
f32 fn_800E90EC(const GameVec3 *a, const GameVec3 *b);
f32 fn_800E9F74(f32 value, int mode);
f32 fn_800DF310(GameVec3 *a, GameVec3 *b, GameVec3 *c, GameVec3 *d);
s32 fn_800DEA40(GameVec3 *a, GameVec3 *b, GameVec3 *c, GameVec3 *d, GameVec3 *e, GameVec3 *out, s32 mode);

/*
 * Intersects the vertical line through from (y 32000 to -32000) with the faces of the active objects. Faces wholly above
 * a limit are left out, and when from is below to also hits above it. The limit is the higher y of from and to, plus the
 * area's center y less its height, plus 30, or 60 when from and to are far apart. Stores the highest hit left, its
 * object and its face, and in highestOut the highest hit before the tests of faces of type 0x7F000000; both heights are
 * rounded by fn_800E9F74. Returns whether something was hit.
 * Flag bits: 1 keeps faces of type 0x7F000000 when from is above to, 2 leaves out faces of that type, 0x20 looks at
 * object 0 only, 0x40 always allows 60, 0x80 leaves out faces of type 0x3F00.
 */
s32 fn_800DC5D8(s32 kind, GameVec3 *from, GameVec3 *to, Area *area, u32 mask, f32 *heightOut, FaceObject **objectOut,
                Face **faceOut, u32 flags, f32 *highestOut)
{
    GameVec3 point;
    GameVec3 start;
    GameVec3 end;
    GameVec3 best;
    FaceObject *object;
    FaceSet *set;
    Face *face;
    GameVec3 *vertices;
    GameEntity *areaEntity;
    GameEntity *entity;
    FaceObject *bestObject;
    Face *bestFace;
    f32 limit;
    f32 height;
    f32 highest;
    s16 i;
    s16 j;

    if (fabs(from->y - to->y) > 25.0) {
        limit = 60.0f;
    } else {
        limit = 30.0f;
    }
    if (sqrtf(fn_800E90EC(from, to)) >= 10.0f) {
        limit = 60.0f;
    }
    if (flags & 0x40) {
        limit = 60.0f;
    }
    start = *from;
    end = *from;
    start.y = 32000.0f;
    end.y = -32000.0f;
    limit = (from->y > to->y ? from->y + limit : to->y + limit) + (area->center.y - area->height);
    /* Never read again; the original makes this copy too. */
    best = *from;
    height = -32000.0f;
    highest = -32000.0f;
    bestObject = NULL;
    bestFace = NULL;
    for (i = 0; i < WORLD->count && !(i > 0 && (flags & 0x20)); i++) {
        object = &WORLD->objects[i];
        if ((object->flags & 0x4000003) != 0x4000003) {
            continue;
        }
        set = &object->set;
        vertices = set->vertices;
        face = set->faces;
        if (set->min.y > limit) {
            continue;
        }
        if (set->max.y < height) {
            continue;
        }
        if (area->value2C != WORLD->value4E1BC && area->value2C == object->valueC) {
            continue;
        }
        areaEntity = area->entity;
        if (areaEntity != NULL && areaEntity->owner7A4 != NULL) {
            entity = object->entity;
            if (entity != NULL) {
                for (j = 0; j < 1000; j++) {
                    if (entity->unk250 == 0) {
                        break;
                    }
                    entity = (GameEntity *)entity->unk250;
                }
                if (areaEntity->owner7A4 == entity) {
                    continue;
                }
            }
        }
        for (j = 0; j < set->count; j++, face++) {
            if (face->value18 >= 1.0471976f) {
                continue;
            }
            if (!(face->flags & mask)) {
                continue;
            }
            if (face->min.y > limit) {
                continue;
            }
            if (face->max.y < height) {
                continue;
            }
            if (fn_800E90EC(&face->center, &start) > face->radius * face->radius) {
                continue;
            }
            if (fn_800DF310(&start, &vertices[face->index4], &vertices[face->index6], &vertices[face->index8]) <
                0.0f) {
                continue;
            }
            if ((face->flags & 0xFF00) == 0xFF00 && kind == 3) {
                continue;
            }
            if ((face->flags & 0xFF00) == 0x7F00 && kind == 1) {
                continue;
            }
            if ((face->flags & 0xFF00) == 0x3F00 && (flags & 0x80)) {
                continue;
            }
            if (fn_800DEA40(&start, &end, &vertices[face->index4], &vertices[face->index6], &vertices[face->index8],
                            &point, 0) != 0) {
                if (from->y < to->y && point.y > limit) {
                    continue;
                }
                if (highest < point.y) {
                    highest = point.y;
                }
                if ((face->flags & 0xFF000000) == 0x7F000000) {
                    if (from->y > to->y && !(flags & 1)) {
                        continue;
                    }
                    if (flags & 2) {
                        continue;
                    }
                }
                if (height < point.y) {
                    height = point.y;
                    bestObject = object;
                    bestFace = face;
                }
            }
        }
    }
    height = fn_800E9F74(height, 3);
    highest = fn_800E9F74(highest, 3);
    *heightOut = height;
    *highestOut = highest;
    *objectOut = bestObject;
    *faceOut = bestFace;
    if (bestObject != NULL) {
        return 1;
    }
    return 0;
}
