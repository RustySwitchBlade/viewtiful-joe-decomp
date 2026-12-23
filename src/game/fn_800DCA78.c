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

double fabs(double value);
f32 fn_800E90EC(const GameVec3 *a, const GameVec3 *b);
f32 fn_800E9F74(f32 value, int mode);
f32 fn_800DF310(GameVec3 *a, GameVec3 *b, GameVec3 *c, GameVec3 *d);
s32 fn_800DEA40(GameVec3 *a, GameVec3 *b, GameVec3 *c, GameVec3 *d, GameVec3 *e, GameVec3 *out, s32 mode);

/*
 * Intersects the vertical line through from (y -32000 to 32000) with the faces of the active objects and keeps the
 * lowest hit. Faces wholly below a limit are left out: the lower y of from and to, less 25, or 60 when their y differ
 * by more than 25, plus the area's center y and height. Stores the hit's height, rounded by fn_800E9F74 and less the
 * area's center y and height, its object and its face, and returns whether something was hit.
 * Flag bits: 0x40 always allows 60, 0x80 leaves out faces of type 0x3F00. The callers pass a tenth argument that is
 * never read.
 */
s32 fn_800DCA78(s32 kind, GameVec3 *from, GameVec3 *to, Area *area, u32 mask, f32 *heightOut, FaceObject **objectOut,
                Face **faceOut, u32 flags, Area *other)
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
    f32 margin;
    f32 limit;
    f32 height;
    f32 top;
    s16 i;
    s16 j;

    if (fabs(from->y - to->y) > 25.0) {
        margin = 60.0f;
    } else {
        margin = 25.0f;
    }
    if (flags & 0x40) {
        margin = 60.0f;
    }
    start = *from;
    end = *from;
    start.y = 32000.0f;
    end.y = -32000.0f;
    top = area->center.y + area->height;
    limit = (from->y >= to->y ? to->y - margin : from->y - margin) + top;
    /* Never read again; the original makes this copy too. */
    best = *from;
    height = 32000.0f;
    bestObject = NULL;
    bestFace = NULL;
    for (i = 0; i < WORLD->count; i++) {
        object = &WORLD->objects[i];
        if ((object->flags & 0x4000003) != 0x4000003) {
            continue;
        }
        set = &object->set;
        vertices = set->vertices;
        face = set->faces;
        if (set->min.y > height) {
            continue;
        }
        if (set->max.y < limit) {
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
            if (face->max.y < limit) {
                continue;
            }
            if (face->min.y > height) {
                continue;
            }
            if (fn_800E90EC(&face->center, &start) > face->radius * face->radius) {
                continue;
            }
            if (fn_800DF310(&end, &vertices[face->index4], &vertices[face->index6], &vertices[face->index8]) < 0.0f) {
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
            if (fn_800DEA40(&end, &start, &vertices[face->index4], &vertices[face->index6], &vertices[face->index8],
                            &point, 0) != 0) {
                if (height > point.y) {
                    height = point.y;
                    bestObject = object;
                    bestFace = face;
                }
            }
        }
    }
    height = fn_800E9F74(height, 3);
    *heightOut = height - top;
    *objectOut = bestObject;
    *faceOut = bestFace;
    if (bestObject != NULL) {
        return 1;
    }
    return 0;
}
