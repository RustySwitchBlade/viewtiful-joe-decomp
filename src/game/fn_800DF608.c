#include "game.h"

typedef struct Matrix {
    f32 m[3][4];
} Matrix;

typedef struct Face {
    u32 flags;
    s16 indices[3];
    u8 padA[0x1C - 0xA];
    GameVec3 center;
    u8 pad28[0x30 - 0x28];
    GameVec3 max;
    GameVec3 min;
} Face;

typedef struct FaceSet {
    s32 count;
    Face *faces;
    s32 vertexCount;
    GameVec3 *vertices;
    GameVec3 center;
    u8 pad1C[0x24 - 0x1C];
    GameVec3 max;
    GameVec3 min;
} FaceSet;

typedef struct FaceObject {
    u32 flags;
    u8 pad4[0x8 - 0x4];
    GameEntity *entity;
    Matrix *matrix;
    s32 value10;
    FaceSet set;
    FaceSet *source;
} FaceObject;

typedef struct World {
    u8 pad0[0x1C];
    FaceObject *objects;
    u8 pad20[0x50 - 0x20];
    s32 count;
    u8 pad54[0x4E17C - 0x54];
    void *buffer;
} World;

/* One 0x60-byte entry of the list that fn_800DDBAC returns for kind 7; only the fields used here. */
typedef struct Area {
    u32 flags;
    GameVec3 offset;
    u8 pad10[0x20 - 0x10];
    f32 height;
    u8 pad24[0x2C - 0x24];
    Matrix *matrix;
    u8 pad30[0x60 - 0x30];
} Area;

/* The 0x38-byte entry that fn_800DDA94 takes; only the fields used here have names. */
typedef struct Entry38 {
    s32 value0;
    GameVec3 position;
    GameVec3 vector10;
    f32 radius;
    f32 value20;
    f32 value24;
    u32 flags;
    u8 value2C;
    u8 value2D;
    u8 value2E;
    u8 value2F;
    u8 value30;
    u8 pad31[3];
    u32 value34;
} Entry38;

#define WORLD ((World *)lbl_803381B0)

FaceObject *fn_8019CDCC(void);
f32 fn_800E90A4(const GameVec3 *a, const GameVec3 *b);
f32 sqrtf(f32);
f32 PSVECDotProduct(const GameVec3 *a, const GameVec3 *b);
s32 fn_800DDBAC(s32 kind, void *entity, Area **areas, s16 *count);
void *memcpy();
void PSMTXIdentity(Matrix *matrix);
void PSMTXMultVec(const Matrix *matrix, const GameVec3 *in, GameVec3 *out);
void PSVECAdd(const GameVec3 *a, const GameVec3 *b, GameVec3 *out);
void PSVECScale(const GameVec3 *in, GameVec3 *out, f32 scale);
void PSVECSubtract(const GameVec3 *a, const GameVec3 *b, GameVec3 *out);
void fn_800DDA94(void *entity, Entry38 *entry, s32 count);
void fn_800EA3D0(GameVec3 *input, GameVec3 *output);
void fn_800EA618(void *link, GameEntity *entity, s32 mode);

/*
 * Returns 1 if, seen from corner a and from corner b of the triangle a, b, c, the direction to the point is not further
 * from either side than the sides are from each other. Returns 0 if two corners are equal.
 */
s32 fn_800DF608(GameVec3 *point, GameVec3 *a, GameVec3 *b, GameVec3 *c)
{
    GameVec3 side1;
    GameVec3 side2;
    GameVec3 toPoint;
    f32 cosSides;
    f32 cos1;
    f32 cos2;

    if (a->x == b->x && a->y == b->y && a->z == b->z) return 0;
    if (b->x == c->x && b->y == c->y && b->z == c->z) return 0;
    if (c->x == a->x && c->y == a->y && c->z == a->z) return 0;

    PSVECSubtract(b, a, &side1);
    PSVECSubtract(c, a, &side2);
    PSVECSubtract(point, a, &toPoint);
    fn_800EA3D0(&side1, &side1);
    fn_800EA3D0(&side2, &side2);
    fn_800EA3D0(&toPoint, &toPoint);
    cosSides = PSVECDotProduct(&side2, &side1);
    cos1 = PSVECDotProduct(&toPoint, &side1);
    cos2 = PSVECDotProduct(&toPoint, &side2);
    if (cosSides - cos1 > 0.000001f) return 0;
    if (cosSides - cos2 > 0.000001f) return 0;

    PSVECSubtract(a, b, &side1);
    PSVECSubtract(c, b, &side2);
    PSVECSubtract(point, b, &toPoint);
    fn_800EA3D0(&side1, &side1);
    fn_800EA3D0(&side2, &side2);
    fn_800EA3D0(&toPoint, &toPoint);
    cosSides = PSVECDotProduct(&side2, &side1);
    cos1 = PSVECDotProduct(&toPoint, &side1);
    cos2 = PSVECDotProduct(&toPoint, &side2);
    if (cosSides - cos1 > 0.000001f) return 0;
    if (cosSides - cos2 > 0.000001f) return 0;
    return 1;
}

/*
 * Gets an object from fn_8019CDCC, links it to the entity and copies the source set into it. The first time, the source
 * set's two offsets are turned into addresses (an address is negative as a signed number).
 */
FaceObject *fn_800DF83C(FaceSet *source, GameEntity *entity, s32 mode)
{
    FaceObject *object = fn_8019CDCC();

    if (object == NULL) return NULL;
    object->flags = 0x4000003;
    fn_800EA618(&object->entity, entity, mode);
    object->source = source;
    if ((s32)source->faces >= 0) {
        source->faces = (Face *)((u32)source->faces + (u32)source);
        source->vertices = (GameVec3 *)((u32)source->vertices + (u32)source);
    }
    object->set = *object->source;
    return object;
}

/*
 * For every object with all of the flags 0x4000003 whose value10 is not -2: copies the source faces to a buffer that
 * starts at 0x805C8000, with room for the vertices behind them, and transforms the centers and vertices by the object's
 * matrix, or only by its translation when the entity has flag 0x400000. Then finds the bounds of each face and of the
 * whole set. An object whose entity doesn't have both low bits of flags8C is skipped and loses its flag 2.
 */
void fn_800DF928(void)
{
    GameVec3 faceMax;
    GameVec3 faceMin;
    GameVec3 max;
    GameVec3 min;
    Matrix matrix;
    FaceObject *object;
    FaceSet *set;
    FaceSet *source;
    Face *sourceFaces;
    Face *faces;
    GameVec3 *sourceVertices;
    GameVec3 *vertices;
    s16 i;
    s16 j;
    s16 k;

    WORLD->buffer = (void *)0x805C8000;
    for (i = 0; i < WORLD->count; i++) {
        object = &WORLD->objects[i];
        if ((object->flags & 0x4000003) != 0x4000003) continue;
        if (object->value10 == -2) continue;
        if (object->entity != NULL) {
            if ((object->entity->flags8C & 3) != 3) {
                object->flags &= ~2;
                continue;
            }
            object->flags |= 2;
        }
        set = &object->set;
        source = object->source;
        sourceFaces = source->faces;
        sourceVertices = source->vertices;
        set->faces = WORLD->buffer;
        WORLD->buffer = (Face *)WORLD->buffer + set->count;
        set->vertices = WORLD->buffer;
        WORLD->buffer = (GameVec3 *)WORLD->buffer + set->vertexCount;
        faces = set->faces;
        vertices = set->vertices;
        memcpy(faces, sourceFaces, set->count * sizeof(Face));
        matrix = *object->matrix;
        if (object->entity != NULL && (object->entity->flags178 & 0x400000)) {
            PSMTXIdentity(&matrix);
            matrix.m[0][3] = object->matrix->m[0][3];
            matrix.m[1][3] = object->matrix->m[1][3];
            matrix.m[2][3] = object->matrix->m[2][3];
        }
        PSMTXMultVec(&matrix, &source->center, &set->center);
        for (j = 0; j < set->count; j++) {
            PSMTXMultVec(&matrix, &sourceFaces[j].center, &faces[j].center);
        }
        for (j = 0; j < set->vertexCount; j++) {
            PSMTXMultVec(&matrix, &sourceVertices[j], &vertices[j]);
        }
        max.x = -32000.0f;
        max.y = -32000.0f;
        max.z = -32000.0f;
        min.x = 32000.0f;
        min.y = 32000.0f;
        min.z = 32000.0f;
        for (j = 0; j < set->count; j++) {
            faceMax.x = -32000.0f;
            faceMax.y = -32000.0f;
            faceMax.z = -32000.0f;
            faceMin.x = 32000.0f;
            faceMin.y = 32000.0f;
            faceMin.z = 32000.0f;
            for (k = 0; k <= 2; k++) {
                if (faceMax.x < vertices[faces[j].indices[k]].x) faceMax.x = vertices[faces[j].indices[k]].x;
                if (faceMax.y < vertices[faces[j].indices[k]].y) faceMax.y = vertices[faces[j].indices[k]].y;
                if (faceMax.z < vertices[faces[j].indices[k]].z) faceMax.z = vertices[faces[j].indices[k]].z;
                if (faceMin.x > vertices[faces[j].indices[k]].x) faceMin.x = vertices[faces[j].indices[k]].x;
                if (faceMin.y > vertices[faces[j].indices[k]].y) faceMin.y = vertices[faces[j].indices[k]].y;
                if (faceMin.z > vertices[faces[j].indices[k]].z) faceMin.z = vertices[faces[j].indices[k]].z;
            }
            faces[j].max = faceMax;
            faces[j].min = faceMin;
            if (max.x < faceMax.x) max.x = faceMax.x;
            if (max.y < faceMax.y) max.y = faceMax.y;
            if (max.z < faceMax.z) max.z = faceMax.z;
            if (min.x > faceMin.x) min.x = faceMin.x;
            if (min.y > faceMin.y) min.y = faceMin.y;
            if (min.z > faceMin.z) min.z = faceMin.z;
        }
        set->min = min;
        set->max = max;
    }
}

/* Returns the y of the kind 7 area's transformed offset plus the area's height, or 0 if the area's flag 1 is not set. */
f32 fn_800DFDBC(s32 index)
{
    Area *areas;
    s16 count;
    GameVec3 position;
    Area *area;
    f32 y;

    fn_800DDBAC(7, NULL, &areas, &count);
    area = &areas[index];
    if (area->flags & 1) {
        PSMTXMultVec(area->matrix, &area->offset, &position);
        position.y += area->height;
        y = position.y;
    } else {
        y = 0.0f;
    }
    return y;
}

/* Passes fn_800DDA94 an entry of radius 10 every 40 units on the line from start to end, at most 32 of them. */
void fn_800DFE40(void *entity, GameVec3 *start, GameVec3 *end, s32 flags)
{
    Entry38 entry = {
        -1, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, 10.0f, 0.0f, 0.0f, 0x80000801, 0, 0, 0xFE, 0, 10, {0, 0, 0}, 0
    };
    GameVec3 direction;
    GameVec3 position;
    f32 length;
    s16 i;

    length = sqrtf(fn_800E90A4(end, start));
    PSVECSubtract(end, start, &direction);
    fn_800EA3D0(&direction, &direction);
    for (i = 0; i < 32; i++) {
        PSVECScale(&direction, &position, i * 20.0f * 2.0f);
        PSVECAdd(start, &position, &position);
        if (sqrtf(fn_800E90A4(&position, start)) >= length) continue;
        entry.position = position;
        entry.flags |= flags;
        fn_800DDA94(entity, &entry, 1);
    }
}
