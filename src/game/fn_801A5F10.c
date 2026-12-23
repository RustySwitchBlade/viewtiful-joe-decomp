/* Cloth simulation step: rest lengths, pins, floor, collision, constraint relaxation,
   normals, and the s16 vertex and normal arrays the display list reads. */
#include "game.h"

/* Cloth simulation work, pointed to by the entity's word at 0x770. */
typedef struct {
    u32 flags;            /* 0x00: bit 0 = rest lengths computed */
    u8 pad4[0x1C - 0x4];
    GameVec3 push;        /* 0x1C: added to every vertex this frame, then cleared */
    s8 cols;              /* 0x28 */
    s8 rows;              /* 0x29 */
    s8 pinMinCol;         /* 0x2A */
    s8 pinMaxCol;         /* 0x2B */
    s8 pinMinRow;         /* 0x2C */
    s8 pinMaxRow;         /* 0x2D */
    u8 shift;             /* 0x2E */
    u8 pad2F;
    u32 *vertexFlags;     /* 0x30 */
    u32 flagsSize;        /* 0x34 */
    GameVec3 *positions;  /* 0x38: two per vertex */
    f32 *lengths;         /* 0x3C: four per vertex */
} ClothWork;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} MeshVertex;

typedef struct {
    u8 pad0[0x28];
    u8 shift;             /* 0x28 */
    u8 pad29[0x30 - 0x29];
    MeshVertex *vertices; /* 0x30 */
    u8 pad34[4];
    u16 count;            /* 0x38 */
} MeshData;

typedef struct {
    u8 pad0[4];
    MeshData *data;       /* 0x04 */
    u8 pad8[0x30 - 0x8];
    s16 *positionsOut;    /* 0x30 */
    u8 pad34[4];
    s16 *normalsOut;      /* 0x38 */
} MeshDesc;

/* The cloth parameter block at entity+0xCC. */
typedef struct {
    u8 pad0[0x38];
    f32 wind38;
} ClothParams;

/* Entity words this function reads that game_entity.h does not name. */
typedef struct {
    u8 pad0[0x104];
    f32 wind104;
    u8 pad108[0x770 - 0x108];
    ClothWork *cloth770;
} ClothEntity;
#define CE(e) ((ClothEntity *)(e))

typedef struct {
    u8 pad0[0x52478];
    f32 step52478;
} GameClothWords;
#define GCW ((GameClothWords *)lbl_803381B0)

f32 sqrtf(f32);
void *memset(void *, int, unsigned long);
void fn_801A5B34(GameEntity *, ClothWork *, GameVec3 *, MeshVertex *, s32);
void fn_801A5D70(s16 col, s16 row, s16 cols, s16 rows, s32 k, u32 *vertexFlags, GameVec3 *positions, ClothWork *w, GameEntity *e);
void fn_800DB468(s32, GameEntity *);
void fn_800DB65C(s32, GameEntity *, GameVec3 *, GameVec3 *);
void fn_800EA4BC(GameVec3 *, GameVec3 *, GameVec3 *);
void fn_800EA3D0(GameVec3 *, GameVec3 *);
void DCStoreRangeNoSync(void *, u32);
void PPCSync(void);

#define DIST(a, b) sqrtf(((b).x - (a).x) * ((b).x - (a).x) + ((b).y - (a).y) * ((b).y - (a).y) + ((b).z - (a).z) * ((b).z - (a).z))
/* Rest length of the spring from (row, col) to (nr, nc), when that vertex exists. */
#define SPRING(slot, nr, nc)                                                  \
    r = nr;                                                                   \
    c = nc;                                                                   \
    if (c >= 0 && c < cols && r >= 0 && r < rows) {                           \
        k = row * cols + col;                                                 \
        idx = r * cols + c;                                                   \
        lengths[slot] = DIST(pos[k * 2], pos[idx * 2]);                       \
    }

void fn_801A5F10(GameEntity *e, s32 unused, MeshDesc *desc) {
    GameVec3 hit;
    GameVec3 delta[4];
    GameVec3 normal[4];
    GameVec3 sum;
    u8 has[4];
    ClothWork *w = CE(e)->cloth770;
    MeshData *mesh = desc->data;
    ClothParams *params = (ClothParams *)((u8 *)e + 0xCC);
    GameEntity *owner = (GameEntity *)e->unk250;
    s16 *normalsOut = desc->normalsOut;
    MeshVertex *src = mesh->vertices;
    GameVec3 *pos = w->positions;
    u32 *vflags = w->vertexFlags;
    u32 flagsSize = w->flagsSize;
    f32 *lengths;
    s32 cols = w->cols;
    s32 rows = w->rows;
    s32 total;
    s32 k;
    s32 idx;
    s8 row;
    s8 col;
    s8 c;
    s8 r;
    s32 again;

    if (!(w->flags & 1)) {
        w->flags |= 1;
        w->shift = mesh->shift;
        for (k = 0; k < mesh->count; k++) {
            pos[k].x = (f32)(src[k].x >> w->shift);
            pos[k].y = (f32)(src[k].y >> w->shift);
            pos[k].z = (f32)(src[k].z >> w->shift);
        }
        lengths = w->lengths;
        for (row = 0; row < rows; row++) {
            for (col = 0; col < cols; col++) {
                SPRING(0, row + 1, col);
                SPRING(1, row, col + 1);
                SPRING(2, row + 1, col + 1);
                SPRING(3, row + 1, col - 1);
                lengths += 4;
            }
        }
    }

    memset(vflags, 0, flagsSize);
    total = rows * cols;
    for (row = 0; row < rows; row++) {
        for (col = 0; col < cols; col++) {
            k = (row * cols + col) * 2;
            if (col >= w->pinMinCol && col <= w->pinMaxCol && row >= w->pinMinRow && row <= w->pinMaxRow) {
                fn_801A5B34(e, w, pos, src, k);
                vflags[k] |= 7;
            } else if (owner->flags174 & 0x200) {
                pos[k].y += GCW->step52478 * 6.0f * params->wind38;
            } else {
                pos[k].y -= GCW->step52478 * 6.0f * params->wind38;
            }
        }
    }

    for (row = 0; row < rows; row++) {
        for (col = 0; col < cols; col++) {
            k = row * cols + col;
            if (pos[k * 2].y < owner->referenceY) {
                pos[k * 2].y = owner->referenceY;
            }
            pos[k * 2].x += w->push.x;
            pos[k * 2].y += w->push.y;
            pos[k * 2].z += w->push.z;
        }
    }
    w->push.x = 0.0f;
    w->push.y = 0.0f;
    w->push.z = 0.0f;
    fn_800DB468(5, e);

    for (row = 0; row < rows; row++) {
        for (col = 0; col < cols; col++) {
            k = (row * cols + col) * 2;
            if (!(vflags[k] & 1)) {
                fn_800DB65C(5, e, &pos[k], &hit);
                pos[k].x += (hit.x - pos[k].x) * 0.5f;
                pos[k].y += (hit.y - pos[k].y) * 0.5f;
                pos[k].z += (hit.z - pos[k].z) * 0.5f;
            }
        }
    }

    do {
        for (row = 0; row < rows; row++) {
            for (col = cols / 2; col >= 0; col--) {
                k = (row * cols + col) * 2;
                if (vflags[k] & 4) {
                    fn_801A5D70(col, row, cols, rows, k, vflags, pos, w, e);
                }
            }
            for (col = cols / 2 + 1; col < cols; col++) {
                k = (row * cols + col) * 2;
                if (vflags[k] & 4) {
                    fn_801A5D70(col, row, cols, rows, k, vflags, pos, w, e);
                }
            }
        }
        for (k = 0; k < (rows * cols + cols) * 2; k += 2) {
            if (vflags[k] & 4) {
                vflags[k] |= 2;
            }
        }
        again = 0;
        for (k = 0; k < (rows * cols + cols) * 2; k += 2) {
            if (vflags[k] & 8) {
                vflags[k] = (vflags[k] & ~8) | 4;
                again = 1;
            }
        }
    } while (again);

    for (row = 0; row < rows; row++) {
        for (col = 0; col < cols; col++) {
            s16 n;
            s16 j;
            f32 scale;

            for (n = 0; n <= 3; n++) {
                normal[n].x = 0.0f;
                normal[n].y = 0.0f;
                normal[n].z = 0.0f;
                has[n] = 0;
            }
            k = (row * cols + col) * 2;
            idx = ((row - 1) * cols + col) * 2;
            if (row - 1 >= 0) {
                delta[0].x = pos[idx].x - pos[k].x;
                delta[0].y = pos[idx].y - pos[k].y;
                delta[0].z = pos[idx].z - pos[k].z;
                has[0] = 1;
            }
            idx = (row * cols + (col - 1)) * 2;
            if (col - 1 >= 0) {
                delta[1].x = pos[idx].x - pos[k].x;
                delta[1].y = pos[idx].y - pos[k].y;
                delta[1].z = pos[idx].z - pos[k].z;
                has[1] = 1;
            }
            idx = ((row + 1) * cols + col) * 2;
            if (row + 1 < rows) {
                delta[2].x = pos[idx].x - pos[k].x;
                delta[2].y = pos[idx].y - pos[k].y;
                delta[2].z = pos[idx].z - pos[k].z;
                has[2] = 1;
            }
            idx = (row * cols + (col + 1)) * 2;
            if (col + 1 < cols) {
                delta[3].x = pos[idx].x - pos[k].x;
                delta[3].y = pos[idx].y - pos[k].y;
                delta[3].z = pos[idx].z - pos[k].z;
                has[3] = 1;
            }
            if (has[0] && has[1]) {
                fn_800EA4BC(&delta[0], &delta[1], &normal[0]);
            }
            if (has[1] && has[2]) {
                fn_800EA4BC(&delta[1], &delta[2], &normal[1]);
            }
            if (has[2] && has[3]) {
                fn_800EA4BC(&delta[2], &delta[3], &normal[2]);
            }
            if (has[3] && has[0]) {
                fn_800EA4BC(&delta[3], &delta[0], &normal[3]);
            }
            sum.x = normal[0].x + normal[1].x + normal[2].x + normal[3].x;
            sum.y = normal[0].y + normal[1].y + normal[2].y + normal[3].y;
            sum.z = normal[0].z + normal[1].z + normal[2].z + normal[3].z;
            fn_800EA3D0(&sum, &sum);
            scale = 1.0f;
            for (j = 0; j <= 13; j++) {
                scale += scale;
            }
            normalsOut[k * 3 + 0] = (s16)(sum.x * scale);
            normalsOut[k * 3 + 1] = (s16)(sum.y * scale);
            normalsOut[k * 3 + 2] = (s16)(sum.z * scale);
        }
    }

    for (k = 0; k < mesh->count; k += 2) {
        s32 j = (k + 1) * 3;

        pos[k + 1] = pos[k];
        normalsOut[j] = normalsOut[j - 3];
        normalsOut[j + 1] = normalsOut[j - 2];
        normalsOut[j + 2] = normalsOut[j - 1];
    }
    for (k = 1; k < mesh->count; k += 2) {
        normalsOut[k * 3 + 0] = -normalsOut[k * 3 + 0];
        normalsOut[k * 3 + 1] = -normalsOut[k * 3 + 1];
        normalsOut[k * 3 + 2] = -normalsOut[k * 3 + 2];
    }
    {
        s16 *out = desc->positionsOut;

        pos = w->positions;
        for (k = 0; k < mesh->count; k++) {
            out[k * 3 + 0] = (s16)pos[k].x;
            out[k * 3 + 1] = (s16)pos[k].y;
            out[k * 3 + 2] = (s16)pos[k].z;
        }
        DCStoreRangeNoSync(out, mesh->count * 6);
        PPCSync();
    }
}
