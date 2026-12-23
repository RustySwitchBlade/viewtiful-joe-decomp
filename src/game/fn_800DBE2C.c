#include "game.h"

typedef struct Face {
    u32 flags;
    s16 index4;
    s16 index6;
    s16 index8;
    u8 padA[0x18 - 0xA];
    f32 value18;
    GameVec3 center;
    f32 radius;
    u8 pad2C[0x48 - 0x2C];
} Face;

typedef struct FaceSet {
    s32 count;
    Face *faces;
    u8 pad8[0xC - 0x8];
    GameVec3 *vertices;
    GameVec3 center;
    f32 radius;
    u8 pad20[0x40 - 0x20];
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

void PSVECAdd(const GameVec3 *a, const GameVec3 *b, GameVec3 *out);
f32 sqrtf(f32 value);
double fabs(double value);
void fn_800DC4DC(const GameVec3 *a, const GameVec3 *b, const Area *area, GameVec3 *out, f32 *distanceOut);
f32 fn_800E90A4(const GameVec3 *a, const GameVec3 *b);
f32 fn_800E9F74(f32 value, int mode);
f32 fn_800DF310(GameVec3 *a, GameVec3 *b, GameVec3 *c, GameVec3 *d);
f32 fn_800DF370(GameVec3 *a, GameVec3 *b, GameVec3 *c, GameVec3 *d, GameVec3 *e);
f32 fn_800DF3D0(GameVec3 *a, GameVec3 *b, GameVec3 *c, GameVec3 *d, GameVec3 *e);
s32 fn_800DDE20(GameVec3 *a, GameVec3 *b, f32 radius, f32 height, GameVec3 *c, GameVec3 *d, GameVec3 *e,
                GameVec3 *out);
s32 fn_800DEA40(GameVec3 *a, GameVec3 *b, GameVec3 *c, GameVec3 *d, GameVec3 *e, GameVec3 *out, s32 mode);

/*
 * Tests the segment from..to, both ends moved by the area's center and one unit up, against the faces of the active
 * objects, highest order4 first. Keeps the hit nearest to the end point, shortening the segment to it each time.
 * Stores the hit (from itself when there is none) rounded by fn_800E9F74, its object and its face, and returns whether
 * something was hit at another x or z than from's.
 * Flag bits: 8 skips the value18 test, 0x10 tests with fn_800DEA40 instead of fn_800DDE20, 0x20 tests only object 0's
 * faces, 0x80 leaves out faces of type 0x3F00.
 */
s32 fn_800DBE2C(s32 kind, GameVec3 *from, GameVec3 *to, Area *area, u32 mask, GameVec3 *hit, FaceObject **objectOut,
                Face **faceOut, u32 flags)
{
    GameVec3 point;
    GameVec3 best;
    GameVec3 end;
    GameVec3 start;
    GameVec3 middle;
    f32 radius;
    FaceObject *object;
    FaceSet *set;
    Face *face;
    GameVec3 *vertices;
    GameEntity *areaEntity;
    GameEntity *entity;
    FaceObject *bestObject = NULL;
    Face *bestFace = NULL;
    f32 bestDistance;
    f32 distance;
    s16 pass;
    s16 i;
    s16 j;

    PSVECAdd(from, &area->center, &start);
    PSVECAdd(to, &area->center, &end);
    start.y += 1.0f;
    end.y += 1.0f;
    fn_800DC4DC(&start, &end, area, &middle, &radius);
    best = *from;
    bestDistance = 1024000000.0f;
    for (i = 0; i < WORLD->count; i++) {
        object = &WORLD->objects[i];
        if ((object->flags & 0x4000003) == 0x4000003) {
            if (object->order5 != 0) {
                object->order4 = object->order5;
            } else if (object->entity != NULL) {
                if (object->entity->transform.position.x != object->entity->value25C ||
                    object->entity->transform.position.y != object->entity->value260 ||
                    object->entity->transform.position.z != object->entity->value264) {
                    object->order4 = 3;
                } else {
                    object->order4 = 2;
                }
            } else {
                object->order4 = 0;
            }
        }
    }
    for (pass = 3; pass >= 0; pass--) {
        for (i = 0; i < WORLD->count; i++) {
            object = &WORLD->objects[i];
            if (object->order4 != pass) {
                continue;
            }
            if (flags & 0x20) {
                i = 0;
                pass = 0;
            }
            object = &WORLD->objects[i];
            if ((object->flags & 0x4000003) != 0x4000003) {
                continue;
            }
            set = &object->set;
            vertices = set->vertices;
            face = set->faces;
            if (fn_800E90A4(&object->set.center, &middle) > (set->radius + radius) * (set->radius + radius)) {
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
                if (!(flags & 8) && face->value18 < 1.0471976f) {
                    continue;
                }
                if (!(face->flags & mask)) {
                    continue;
                }
                if (fn_800E90A4(&face->center, &middle) > (face->radius + radius) * (face->radius + radius)) {
                    continue;
                }
                if (fn_800DF310(&end, &vertices[face->index4], &vertices[face->index6], &vertices[face->index8]) <
                    0.0f) {
                    continue;
                }
                if (fn_800DF370(&end, &start, &vertices[face->index4], &vertices[face->index6],
                                &vertices[face->index8]) > 0.0f) {
                    continue;
                }
                if (fn_800DF3D0(&end, &start, &vertices[face->index4], &vertices[face->index6],
                                &vertices[face->index8]) != 0.0f) {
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
                if (!(flags & 0x10)) {
                    if (fn_800DDE20(&end, &start, area->radius, area->height, &vertices[face->index4],
                                    &vertices[face->index6], &vertices[face->index8], &point) != 0) {
                        distance = sqrtf(fn_800E90A4(&point, &end));
                        if (bestDistance > distance) {
                            bestDistance = distance;
                            bestObject = object;
                            bestFace = face;
                            best = point;
                            start = point;
                            fn_800DC4DC(&start, &end, area, &middle, &radius);
                        }
                    }
                } else {
                    if (fn_800DEA40(&end, &start, &vertices[face->index4], &vertices[face->index6],
                                    &vertices[face->index8], &point, 0) != 0) {
                        distance = sqrtf(fn_800E90A4(&point, &end));
                        if (bestDistance > distance) {
                            bestDistance = distance;
                            bestObject = object;
                            bestFace = face;
                            best = point;
                            start = point;
                            fn_800DC4DC(&start, &end, area, &middle, &radius);
                        }
                    }
                }
            }
            if (flags & 0x20) {
                break;
            }
        }
    }
    best.x = fn_800E9F74(best.x, 3);
    best.y = fn_800E9F74(best.y, 3);
    best.z = fn_800E9F74(best.z, 3);
    *hit = best;
    *objectOut = bestObject;
    *faceOut = bestFace;
    if (bestObject != NULL) {
        if (fabs(from->x - best.x) <= 1.1920928955078125e-07 && fabs(from->z - best.z) <= 1.1920928955078125e-07) {
            return 0;
        }
        return 1;
    }
    return 0;
}
