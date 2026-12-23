/* Draws the display lists of an entity's shapes with the matrices, vertex formats and arrays they need. */
#include "game.h"

typedef f32 Mtx[3][4];

/* The words of a drawn entity that this function reads. */
typedef struct {
    u8 pad0[0x84];
    f32 (*mtx84)[4];
    u8 pad88[0x8C - 0x88];
    u32 flags8C;
    u8 pad90[0x178 - 0x90];
    u32 flags178;
    u32 visible[2];       /* 0x17C: one bit per shape, highest bit first */
    u8 pad184[0x2C1 - 0x184];
    u8 kind2C1;
} DrawEntity;

/* A display list of listSize bytes follows each material. */
typedef struct {
    u8 pad0[0x18];
    u32 listSize;
    u8 pad1C[0x20 - 0x1C];
} DrawMaterial;

typedef struct {
    u8 pad0[0x10];
    void *texCoords;
    u8 pad14[0x1A - 0x14];
    u16 materialCount;
    DrawMaterial *materials;
    u32 flags20;
    u8 pad24[0x28 - 0x24];
    u8 shift28;
    u8 pad29[0x30 - 0x29];
    void *positions;
    void *normals;
} Owner;

typedef struct Shape {
    u32 unk0;
    Owner *owner;
    u8 pad8[0xC - 0x8];
    struct Shape *next;
    u8 pad10[0x30 - 0x10];
    void *positions;
    void *out34;
    void *normals;
} Shape;

void GXSetBlendMode(s32, s32, s32, s32);
void GXSetZMode(u8, s32, u8);
void PSMTXConcat(Mtx, Mtx, Mtx);
u32 PSMTXInverse(Mtx, Mtx);
void PSMTXTranspose(Mtx, Mtx);
void fn_800EA148(Mtx);
void GXLoadPosMtxImm(Mtx, u32);
void GXLoadNrmMtxImm(Mtx, u32);
void GXSetCurrentMtx(u32);
void GXClearVtxDesc(void);
void GXSetVtxDesc(s32, s32);
void GXSetVtxAttrFmt(s32, s32, s32, s32, s32);
void GXSetArray(s32, void *, u8);
void GXSetCullMode(s32);
void GXCallDisplayList(void *, u32);
void fn_801A4E04(DrawEntity *, Shape *);
void fn_801A7560(DrawEntity *, DrawMaterial *);
void fn_801A7C94(DrawEntity *, DrawMaterial *);

void fn_801A723C(DrawEntity *e, Shape *shape, Mtx view, s32 useOwner, s32 noMaterials) {
    Mtx m;
    Mtx normal;
    Mtx inverse;
    s16 index;
    u8 zCompare;
    u8 zWrite;
    Owner *owner;
    DrawMaterial *mat;
    u8 *list;
    u32 count;
    u32 i;

    if (e->flags8C & 0x10) {
        GXSetBlendMode(1, 4, 5, 0);
    }
    zCompare = 1;
    if (e->flags178 & 2) {
        zCompare = 0;
    }
    zWrite = 1;
    if (e->flags178 & 1) {
        zWrite = 0;
    }
    GXSetZMode(zCompare, 3, zWrite);
    PSMTXConcat(view, e->mtx84, m);
    PSMTXInverse(m, inverse);
    PSMTXTranspose(inverse, normal);
    fn_800EA148(m);
    fn_800EA148(normal);
    GXLoadPosMtxImm(m, 0);
    GXLoadNrmMtxImm(normal, 0);
    GXSetCurrentMtx(0);

    GXClearVtxDesc();
    GXSetVtxDesc(9, 3);
    GXSetVtxDesc(10, 3);
    GXSetVtxDesc(13, 3);
    GXSetVtxAttrFmt(0, 10, 0, 3, 14);
    GXSetVtxAttrFmt(0, 13, 1, 2, 15);

    for (index = 0; shape != NULL; shape = shape->next, index++) {
        if (!(e->visible[index >> 5] & (0x80000000 >> (index & 31)))) {
            continue;
        }
        owner = shape->owner;
        if (useOwner) {
            GXSetArray(9, owner->positions, 6);
            GXSetArray(10, owner->normals, 6);
            GXSetArray(13, owner->texCoords, 4);
        } else {
            GXSetArray(9, shape->positions, 6);
            GXSetArray(10, shape->normals, 6);
            GXSetArray(13, owner->texCoords, 4);
        }
        if (e->kind2C1 == 2) {
            GXSetVtxAttrFmt(0, 9, 1, 3, 0);
        } else {
            GXSetVtxAttrFmt(0, 9, 1, 3, owner->shift28);
        }
        if (owner->flags20 & 1) {
            GXSetCullMode(2);
        } else {
            GXSetCullMode(0);
        }
        count = owner->materialCount;
        mat = owner->materials;
        for (i = 0; i < count; i++) {
            if (!noMaterials) {
                fn_801A7560(e, mat);
            }
            list = (u8 *)(mat + 1);
            GXCallDisplayList(list, mat->listSize);
            mat = (DrawMaterial *)(list + mat->listSize);
        }
        if (e->flags8C & 0x400) {
            fn_801A4E04(e, shape);
            GXSetArray(9, shape->out34, 6);
            GXSetCullMode(1);
            count = owner->materialCount;
            mat = owner->materials;
            for (i = 0; i < count; i++) {
                if (!noMaterials) {
                    fn_801A7C94(e, mat);
                }
                list = (u8 *)(mat + 1);
                GXCallDisplayList(list, mat->listSize);
                mat = (DrawMaterial *)(list + mat->listSize);
            }
        }
    }
}
