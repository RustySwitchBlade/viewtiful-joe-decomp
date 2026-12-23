#include "game.h"

typedef f32 Mtx[3][4];

typedef struct PackedVertex {
    s16 x;
    s16 y;
    s16 z;
} PackedVertex;

typedef struct SourceVertex {
    PackedVertex vertex;
    s16 blend;              /* index of its matrix in the locked cache */
} SourceVertex;

typedef struct Mesh {
    u8 pad0[0x14];
    void *blends;
    u8 blendCount;
    u8 pad19[0x28 - 0x19];
    u8 shift;
    u8 pad29[0x30 - 0x29];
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

typedef struct Joint {
    Mtx mtx;
    u8 pad30[0x84 - 0x30];
    struct Joint *next;
    u8 pad88[0xA0 - 0x88];
    GameVec3 vectorA0;
    GameVec3 vectorAC;
    u8 padB8[0xCC - 0xB8];
    Mtx mtxCC;
} Joint;

typedef struct Model {
    u8 pad0[0x84];
    f32 (*mtx84)[4];
    u8 pad88[0x168 - 0x88];
    s32 word168;
    u8 pad16C[0x17C - 0x16C];
    u32 visible[1];
} Model;

extern Mtx lbl_8030BFA4[];

void PSMTXInverse(Mtx, Mtx);
void PSMTXConcat(Mtx, Mtx, Mtx);
void DCStoreRangeNoSync(void *start, u32 size);
void PPCSync(void);
void fn_801A5588(u32);                                    /* sets GQR6, the s16 scale fn_801A5590 uses */
void fn_801A5590(void *, SourceVertex *, PackedVertex *); /* matrix times vertex */
void fn_801A55DC(void *, u32);

/* Writes a matrix for each joint to lbl_8030BFA4 and blends them into the locked cache, then transforms both vertex
   arrays of every visible mesh with the blended matrix each vertex names. */
void fn_801A6B70(Model *model, Joint *joint, MeshNode *node)
{
    Mtx inverse;
    Mtx local;
    s32 i;
    s32 j;
    Mesh *mesh;
    SourceVertex *src;
    PackedVertex *dst;

    if (model->word168 != 0) {
        PSMTXInverse(model->mtx84, inverse);
        for (i = 0; joint != NULL; joint = joint->next, i++) {
            joint->vectorAC = joint->vectorA0;
            PSMTXConcat(inverse, joint->mtx, local);
            PSMTXConcat(local, joint->mtxCC, lbl_8030BFA4[i]);
        }
        mesh = node->mesh;
        fn_801A55DC(mesh->blends, mesh->blendCount);
        for (i = 0; node != NULL; node = node->next, i++) {
            if (!(model->visible[i >> 5] & (0x80000000 >> (i & 31)))) {
                continue;
            }
            mesh = node->mesh;
            if (mesh->firstCount == 0) {
                continue;
            }
            fn_801A5588((mesh->shift << 24) | (mesh->shift << 8) | 0x70007);
            src = mesh->first;
            dst = node->first;
            for (j = 0; j < mesh->firstCount; j++) {
                fn_801A5590((void *)(0xE0000000 + src[j].blend * sizeof(Mtx)), &src[j], &dst[j]);
            }
            DCStoreRangeNoSync(dst, mesh->firstCount * 6);
            fn_801A5588(0x32073207);
            src = mesh->second;
            dst = node->second;
            for (j = 0; j < mesh->secondCount; j++) {
                fn_801A5590((void *)(0xE0000000 + src[j].blend * sizeof(Mtx)), &src[j], &dst[j]);
            }
            DCStoreRangeNoSync(dst, mesh->secondCount * 6);
            PPCSync();
        }
    }
}
