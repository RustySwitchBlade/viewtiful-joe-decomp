#include "game.h"

typedef struct PackedVertex {
    s16 x;
    s16 y;
    s16 z;
} PackedVertex;

typedef struct SourceVertex {
    PackedVertex vertex;
    u16 pad;
} SourceVertex;

typedef struct Mesh {
    u8 pad0[0x30];
    SourceVertex *first;
    SourceVertex *second;
    u16 firstCount;
    u16 secondCount;
} Mesh;

typedef struct MeshNode {
    u8 pad0[4];
    Mesh *mesh;
    u8 pad8[4];
    struct MeshNode *next;
    u8 pad10[0x20];
    PackedVertex *first;
    u8 pad34[4];
    PackedVertex *second;
} MeshNode;

typedef struct Model {
    u8 pad0[0x17C];
    u32 visible[1];
} Model;

void DCStoreRangeNoSync(void *start, u32 size);
void PPCSync(void);

void fn_801A6D74(Model *model, s32 unused, MeshNode *node)
{
    s32 i;
    s32 j;
    Mesh *mesh;
    SourceVertex *src;
    PackedVertex *dst;

    for (i = 0; node != NULL; node = node->next, i++) {
        if (!(model->visible[i >> 5] & (0x80000000 >> (i & 31)))) {
            continue;
        }
        mesh = node->mesh;
        if (mesh->firstCount == 0) {
            continue;
        }
        src = mesh->first;
        dst = node->first;
        for (j = 0; j < mesh->firstCount; j++) {
            dst[j] = src[j].vertex;
        }
        DCStoreRangeNoSync(dst, mesh->firstCount * 6);
        src = mesh->second;
        dst = node->second;
        for (j = 0; j < mesh->secondCount; j++) {
            dst[j] = src[j].vertex;
        }
        DCStoreRangeNoSync(dst, mesh->secondCount * 6);
        PPCSync();
    }
}
