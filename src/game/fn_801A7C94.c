/* Sets up one TEV stage with a texture of the game state and, when the material's flag 4 is set, a second one with
   the material's texture textureE and an alpha test. */
#include "game.h"

typedef struct {
    u32 words[8];
} TexObj;

/* The words of a drawn entity that this function reads. */
typedef struct {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 pad90[0x10C - 0x90];
    TexObj *textures;     /* 0x10C */
    u8 pad110[0x178 - 0x110];
    u32 flags178;
} DrawEntity;

typedef struct {
    u8 pad0[0xB];
    u8 flagsB;
    u8 padC[0xE - 0xC];
    u8 textureE;
    u8 padF[0x14 - 0xF];
    u8 alphaRef14;
} DrawMaterial;

typedef struct {
    u8 pad0[0x6F0];
    TexObj tex6F0;
} GameDrawWords;
#define GDW ((GameDrawWords *)lbl_803381B0)

void GXLoadTexObj(TexObj *, s32);
void GXSetTexCoordGen2(s32, s32, s32, u32, u8, u32);
void GXSetTevOrder(s32, s32, s32, s32);
void GXSetZCompLoc(u8);
void GXSetAlphaCompare(s32, u8, s32, s32, u8);
void GXSetNumTexGens(u8);
void GXSetNumTevStages(u8);
void GXSetNumIndStages(u8);
void fn_801A8B38(s32, s32);

void fn_801A7C94(DrawEntity *e, DrawMaterial *mat)
{
    s32 coord = 0;
    s32 map = 0;
    s32 stage = 0;
    s32 color;
    s32 op;

    if (e->flags8C & 0x10) {
        color = 5;
        op = 0;
    } else {
        color = 0xFF;
        op = 3;
    }

    GXLoadTexObj(&GDW->tex6F0, map);
    GXSetTexCoordGen2(coord, 1, 4, 0x3C, 0, 0x7D);
    GXSetTevOrder(stage, coord, map, color);
    fn_801A8B38(stage, op);
    map++;
    coord++;
    stage++;

    if (mat->flagsB & 4) {
        e->flags178 |= 0x400;
        GXSetZCompLoc(0);
        GXSetAlphaCompare(4, mat->alphaRef14, 1, 4, 0xFF);
        GXLoadTexObj(&e->textures[mat->textureE], map);
        GXSetTexCoordGen2(coord, 1, 4, 0x3C, 0, 0x7D);
        GXSetTevOrder(stage, coord, map, 0xFF);
        fn_801A8B38(stage, 0);
        coord++;
        stage++;
    } else {
        GXSetZCompLoc(1);
        GXSetAlphaCompare(7, 0, 0, 7, 0);
    }

    GXSetNumTexGens(coord);
    GXSetNumTevStages(stage);
    GXSetNumIndStages(0);
}
