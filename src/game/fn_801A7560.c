/* Sets up texture coordinates, textures and TEV stages for one material of a model. */
#include "game.h"

typedef f32 Mtx[3][4];

typedef struct {
    u32 words[8];
} TexObj;

/* The words of a drawn entity that this function reads. */
typedef struct {
    u8 pad0[0x84];
    f32 (*mtx84)[4];
    u8 pad88[0x8C - 0x88];
    u32 flags8C;
    u8 pad90[0x10C - 0x90];
    TexObj *textures;     /* 0x10C */
    u8 pad110[0x114 - 0x110];
    TexObj tex114;
    TexObj tex134;        /* set up here from data154 */
    void *data154;
    u8 size158;           /* width and height of data154 */
    u8 pad159[0x178 - 0x159];
    u32 flags178;
    u8 pad17C[0x27C - 0x17C];
    Mtx mtx27C;
    s8 texFrom[8];        /* 0x2AC: a material's texture index ... */
    u8 texTo[8];          /* 0x2B4: ... and the index used in its place */
    u8 pad2BC[0x2BF - 0x2BC];
    s8 texSwapCount;      /* 0x2BF */
} DrawEntity;

typedef struct {
    u8 pad0[0xB];
    u8 flagsB;
    u8 textureC;
    u8 padD;
    u8 textureE;
    u8 padF[0x14 - 0xF];
    u8 alphaRef14;
} DrawMaterial;

typedef struct {
    u8 pad0[0x670];
    TexObj tex670;
    TexObj tex690;
    u8 pad6B0[0x1A58 - 0x6B0];
    Mtx mtx1A58;
    u8 pad1A88[0x1B68 - 0x1A88];
    f32 fovY1B68;
} GameDrawWords;
#define GDW ((GameDrawWords *)lbl_803381B0)

void DCFlushRange(void *, u32);
void GXInitTexObj(TexObj *, void *, u16, u16, s32, s32, s32, u8);
void GXLoadTexObj(TexObj *, s32);
void GXLoadTexMtxImm(Mtx, u32, s32);
void GXSetIndTexMtx(s32, f32 (*)[3], s8);
void GXSetIndTexCoordScale(s32, s32, s32);
void GXSetIndTexOrder(s32, s32, s32);
void GXSetTevIndWarp(s32, s32, u8, u8, s32);
void GXSetTexCoordGen2(s32, s32, s32, u32, u8, u32);
void GXSetTevOrder(s32, s32, s32, s32);
void GXSetTevColorIn(s32, s32, s32, s32, s32);
void GXSetTevColorOp(s32, s32, s32, s32, u8, s32);
void GXSetTevAlphaIn(s32, s32, s32, s32, s32);
void GXSetTevAlphaOp(s32, s32, s32, s32, u8, s32);
void GXSetZCompLoc(u8);
void GXSetAlphaCompare(s32, u8, s32, s32, u8);
void GXSetNumTexGens(u8);
void GXSetNumTevStages(u8);
void GXSetNumIndStages(u8);
void C_MTXLightPerspective(Mtx, f32, f32, f32, f32, f32, f32);
void PSMTXConcat(Mtx, Mtx, Mtx);
void fn_800EA148(Mtx);
void fn_801A8B38(s32, s32);

void fn_801A7560(DrawEntity *e, DrawMaterial *mat) {
    Mtx light;
    Mtx m;
    f32 indMtx[2][3];
    s32 coord = 0;
    s32 ind = 0;
    s32 map = 0;
    s32 mtx = 0x1E;
    s32 stage;
    s32 color;
    s32 op;
    s32 tex;
    s32 kind;
    s16 i;

    if (e->flags8C & 0x10) {
        color = (e->flags8C & 0x100) ? 5 : 4;
        op = 0;
    } else {
        color = 0xFF;
        op = 3;
    }

    tex = mat->textureC;
    for (i = 0; i < e->texSwapCount; i++) {
        if (tex == e->texFrom[i]) {
            tex = e->texTo[i];
        }
    }

    if (e->flags178 & 8) {
        DCFlushRange(e->data154, e->size158 * e->size158 * 2);
        GXInitTexObj(&e->tex134, e->data154, e->size158, e->size158, 3, 1, 1, 0);
        indMtx[0][0] = 0.5f;
        indMtx[0][1] = 0.0f;
        indMtx[0][2] = 0.0f;
        indMtx[1][0] = 0.0f;
        indMtx[1][1] = 0.5f;
        indMtx[1][2] = 0.0f;
        GXSetIndTexMtx(1, indMtx, 0);
        GXSetIndTexCoordScale(ind, 0, 0);
        GXSetTexCoordGen2(coord, 1, 4, 0x3C, 0, 0x7D);
        GXLoadTexObj(&e->tex134, map);
        GXSetIndTexOrder(ind, coord, map);
        GXSetTevIndWarp(0, ind, 1, 0, 1);
        map++;
        ind++;
        coord++;
    }

    kind = 0;
    if (e->flags178 & 0x10) {
        kind = 0x10;
    }
    if (e->flags178 & 0x40) {
        kind = 0x40;
    }
    switch (kind) {
    case 0x10:
        fn_800EA148(e->mtx27C);
        GXLoadTexMtxImm(e->mtx27C, mtx, 1);
        GXSetTexCoordGen2(coord, 1, 4, mtx, 0, 0x7D);
        mtx += 4;
        break;
    case 0x40:
        C_MTXLightPerspective(light, GDW->fovY1B68, 4.0f / 3.0f, 0.5f, -0.5f, 0.5f, 0.5f);
        PSMTXConcat(GDW->mtx1A58, e->mtx84, m);
        PSMTXConcat(light, m, m);
        fn_800EA148(m);
        GXLoadTexMtxImm(m, mtx, 0);
        GXSetTexCoordGen2(coord, 0, 0, mtx, 0, 0x7D);
        mtx += 4;
        break;
    default:
        GXSetTexCoordGen2(coord, 1, 4, 0x3C, 0, 0x7D);
        break;
    }

    if (e->flags178 & 0x40) {
        GXLoadTexObj(&e->tex114, map);
    } else {
        GXLoadTexObj(&e->textures[tex], map);
    }

    if (e->flags178 & 0x80) {
        GXSetTevOrder(0, coord, map, 4);
        GXSetTevColorIn(0, 8, 0xF, 0xF, 0xA);
        GXSetTevColorOp(0, 0, 0, 0, 1, 0);
        GXSetTevAlphaIn(0, 7, 0, 4, 7);
        GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
        GXSetTevOrder(1, 0xFF, 0xFF, 5);
        GXSetTevColorIn(1, 0xA, 0xF, 0xF, 0);
        GXSetTevColorOp(1, 1, 0, 0, 1, 0);
        GXSetTevAlphaIn(1, 7, 0, 4, 7);
        GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
        map++;
        stage = 2;
        coord++;
    } else {
        GXSetTevOrder(0, coord, map, color);
        fn_801A8B38(0, op);
        map++;
        coord++;
        stage = 1;
    }

    if (mat->flagsB & 4) {
        e->flags178 |= 0x400;
        if (e->flags178 & 8) {
            GXSetIndTexCoordScale(ind, 0, 0);
            GXSetTexCoordGen2(coord, 1, 4, 0x3C, 0, 0x7D);
            GXLoadTexObj(&e->tex134, map);
            GXSetIndTexOrder(ind, coord, map);
            GXSetTevIndWarp(stage, ind, 1, 0, 1);
            coord++;
            map++;
            ind++;
        }
        GXSetZCompLoc(0);
        GXSetAlphaCompare(4, mat->alphaRef14, 1, 4, 0xFF);
        GXLoadTexObj(&e->textures[mat->textureE], map);
        if ((e->flags178 & 0x30) == 0x10) {
            fn_800EA148(e->mtx27C);
            GXLoadTexMtxImm(e->mtx27C, mtx, 1);
            GXSetTexCoordGen2(coord, 1, 4, mtx, 0, 0x7D);
        } else {
            GXSetTexCoordGen2(coord, 1, 4, 0x3C, 0, 0x7D);
        }
        GXSetTevOrder(stage, coord, map, 0xFF);
        fn_801A8B38(stage, 0);
        map++;
        coord++;
        stage++;
    } else {
        GXSetZCompLoc(1);
        GXSetAlphaCompare(7, 0, 0, 7, 0);
    }

    if (e->flags8C & 0x100) {
        GXLoadTexObj(&GDW->tex670, map);
        GXSetTexCoordGen2(coord, 0xA, 0x13, 0x3C, 0, 0x7D);
        GXSetTevOrder(stage, coord, map, 0xFF);
        GXSetTevColorIn(stage, 0xF, 8, 0, 0xF);
        GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
        GXSetTevAlphaIn(stage, 7, 4, 0, 7);
        GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
        map++;
        coord++;
        stage++;
    }

    if ((e->flags8C & 0x210) == 0x200) {
        GXLoadTexObj(&GDW->tex690, map);
        GXSetTexCoordGen2(coord, 0xA, 0x14, 0x3C, 0, 0x7D);
        GXSetTevOrder(stage, coord, map, 0xFF);
        GXSetTevColorIn(stage, 8, 0xF, 0xF, 0);
        GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
        GXSetTevAlphaIn(stage, 7, 4, 0, 7);
        GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
        coord++;
        stage++;
    }

    GXSetNumTexGens(coord);
    GXSetNumTevStages(stage);
    GXSetNumIndStages(ind);
}
