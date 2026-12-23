#include "game.h"
#include "game_math.h"

typedef f32 Mtx[3][4];
typedef f32 Mtx44[4][4];

typedef struct { u32 w[8]; } TexObj;
typedef struct { u32 w[3]; } TlutObj;

/* The SDK's texture header (dolphin/tpl.h). */
typedef struct TexHeader {
    u16 height;
    u16 width;
    u32 format;
    void *data;
    u32 wrapS;
    u32 wrapT;
    u32 minFilter;
    u32 magFilter;
    f32 lodBias;
    u8 edgeLod;
    u8 minLod;
    u8 maxLod;
    u8 unpacked;
} TexHeader;

/* The SDK's palette header (dolphin/tpl.h). */
typedef struct ClutHeader {
    u16 count;
    u8 unpacked;
    u8 pad3;
    u32 format;
    void *data;
} ClutHeader;

typedef struct Descriptor {
    TexHeader *texture;
    ClutHeader *clut;
} Descriptor;

/* A texture file: offsets from its start until the first use turns them into pointers. */
typedef struct TexFile {
    u8 pad0[0xC];
    Descriptor descriptor;
} TexFile;

typedef struct Entry {
    TexObj obj;
    TlutObj tlut;
    Mtx mtx;
    TexHeader *header;
    void *data;
    u16 flags;
    u16 id;
} Entry;

typedef struct Tables {
    u8 pad0[0xA0];
    Entry *entries;
    u8 padA4[0x4D708 - 0xA4];
    u16 slots[0x500];
    u16 next;
} Tables;

/* The effect record (0x388 bytes): only the fields used here. */
typedef struct Effect {
    u8 pad0[0x10];
    Mtx matrix;              /* 0x10 */
    GameVec3 position;       /* 0x40 */
    u8 pad4C[0x74 - 0x4C];
    GameVec3 rotation;       /* 0x74 */
    u8 pad80[0x90 - 0x80];
    f32 scaleX;              /* 0x90 */
    f32 scaleY;              /* 0x94 */
    f32 scale;               /* 0x98 */
    u8 pad9C[0xD0 - 0x9C];
    u32 flags;               /* 0xD0 */
    u8 padD4[0xE0 - 0xD4];
    f32 u, v;                /* 0xE0 */
    u8 padE8[0xEC - 0xE8];
    f32 width, height;       /* 0xEC */
    u8 padF4[0xF8 - 0xF4];
    GameVec3 vectorF8;       /* 0xF8 */
    u8 pad104[0x10C - 0x104];
    u32 blendMode;           /* 0x10C */
    u8 pad110[0x224 - 0x110];
    u16 texture;             /* 0x224 */
    u8 pad226[0x230 - 0x226];
    GameVec3 vector230;      /* 0x230 */
    f32 scale23C;            /* 0x23C */
    f32 scale240;            /* 0x240 */
    f32 scale244;            /* 0x244 */
} Effect;

/* The SDK's write-gather FIFO (GXWGFifo, at 0xCC008000; defined in ldscript.tpl). Declared
   as an unsized array, a matching aid: a scalar would be addressed as small data. */
typedef union { s16 s16v; f32 f32v; } Pipe;
extern volatile Pipe GXWGFifo[];
static inline void GXPosition3f32(f32 x, f32 y, f32 z) {
    GXWGFifo[0].f32v = x;
    GXWGFifo[0].f32v = y;
    GXWGFifo[0].f32v = z;
}
static inline void GXTexCoord2s16(s16 s, s16 t) {
    GXWGFifo[0].s16v = s;
    GXWGFifo[0].s16v = t;
}

void GXInitTexObj(TexObj *, void *, u16, u16, u32, u32, u32, u8);
void GXInitTexObjCI(TexObj *, void *, u16, u16, u32, u32, u32, u8, u32);
void GXInitTlutObj(TlutObj *, void *, u32, u16);
void GXInitTexObjLOD(TexObj *, u32, u32, f32, f32, f32, u8, u8, u32);
void GXSetCullMode(s32);
void PSMTXIdentity(Mtx);
void PSMTXConcat(Mtx, Mtx, Mtx);
void PSMTXRotRad(Mtx, char, f32);
void PSMTXTrans(Mtx, f32, f32, f32);
void PSMTXScale(Mtx, f32, f32, f32);
void C_MTXOrtho(Mtx44, f32, f32, f32, f32, f32, f32);
void GXSetProjection(Mtx44, s32);
void GXLoadNrmMtxImm(Mtx, u32);
void GXLoadPosMtxImm(Mtx, u32);
void GXSetCurrentMtx(u32);
void GXSetAlphaCompare(s32, u8, s32, s32, u8);
void GXSetBlendMode(s32, s32, s32, s32);
void GXClearVtxDesc(void);
void GXSetVtxDesc(s32, s32);
void GXSetVtxAttrFmt(s32, s32, s32, s32, s32);
void GXBegin(s32, s32, s32);
void fn_800EA148(Mtx);
void *fn_800C418C(s32);
void fn_800C45D4(Effect *);

/* Sets up the texture entry for an index from a texture file: turns the file's offsets into pointers if that has not
   been done yet, fills the texture and palette objects, and sets the matrix that scales x by 256 / width and y by 256 / height. */
void fn_800C35F4(TexFile *file, s32 index)
{
    Tables *t = (Tables *)lbl_803381B0;
    Entry *entries = t->entries;
    u32 slot = t->slots[index];
    Descriptor *d = &file->descriptor;
    Entry *e;
    f32 (*mtx)[4];

    if ((s32)d->texture >= 0) {
        d->texture = (TexHeader *)((u32)file + (u32)d->texture);
        d->clut = (ClutHeader *)((u32)file + (u32)d->clut);
        d->texture->data = (void *)((u32)file + (u32)d->texture->data);
        d->clut->data = (void *)((u32)file + (u32)d->clut->data);
    }
    e = &entries[slot];
    mtx = e->mtx;
    e->header = d->texture;
    e->data = file;
    if (d->texture->format - 8 <= 1) {
        GXInitTexObjCI(&e->obj, d->texture->data, d->texture->width, d->texture->height, d->texture->format, 0, 0, 0, 0);
        GXInitTlutObj(&e->tlut, d->clut->data, d->clut->format, d->clut->count);
    } else {
        GXInitTexObj(&e->obj, d->texture->data, d->texture->width, d->texture->height, d->texture->format, 0, 0, 0);
    }
    GXInitTexObjLOD(&e->obj, 1, 1, d->texture->minLod, d->texture->maxLod, d->texture->lodBias, 0, d->texture->edgeLod, 0);
    PSMTXScale(mtx, 2.0f / (d->texture->width * 0.0078125f), 2.0f / (d->texture->height * 0.0078125f), 1.0f);
}

/* Draws one effect as a flat textured quad under an orthographic projection. With flag 0x4000 the matrix
   scales and turns the quad about vector230 and then adds position; without it the matrix is the identity
   and x and y of position go into the vertices. Flags 4 and 2 swap the texture coordinates in u and v. */
void fn_800C37E0(Effect *e)
{
    Mtx44 projection;
    Mtx toOrigin;
    Mtx turn;
    Mtx back;
    Mtx scale;
    GameVec3 size;
    f32 x, y, z, w, h;
    f32 sx, sy;
    s16 u, v, tw, th;
    s16 u0, v0, u1, v1;

    GXSetCullMode(0);
    C_MTXOrtho(projection, 0.0f, 448.0f, 0.0f, 512.0f, 0.0f, -100.0f);
    GXSetProjection(projection, 1);
    PSMTXIdentity(e->matrix);
    if (e->flags & 0x4000) {
        size.x = e->scale23C * e->scale244;
        size.y = e->scale240 * e->scale244;
        PSMTXRotRad(turn, 'z', e->rotation.z * GAME_PI / 2048.0f);
        PSMTXTrans(toOrigin, -e->vector230.x, -e->vector230.y, 0.0f);
        PSMTXTrans(back, e->vector230.x, e->vector230.y, 0.0f);
        PSMTXScale(scale, size.x, size.y, 1.0f);
        PSMTXConcat(scale, toOrigin, e->matrix);
        PSMTXConcat(turn, e->matrix, e->matrix);
        PSMTXConcat(back, e->matrix, e->matrix);
        e->matrix[0][3] += e->position.x;
        e->matrix[1][3] += e->position.y;
        e->matrix[2][3] += e->position.z;
    }
    fn_800EA148(e->matrix);
    GXLoadNrmMtxImm(e->matrix, 0);
    GXLoadPosMtxImm(e->matrix, 0);
    GXSetCurrentMtx(0);
    fn_800C418C(e->texture);
    fn_800C45D4(e);
    GXSetAlphaCompare(4, 1, 1, 4, 1);
    GXSetBlendMode(e->blendMode >> 24, (e->blendMode >> 16) & 0xFF, (e->blendMode >> 8) & 0xFF, e->blendMode & 0xFF);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(13, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 13, 1, 3, 8);
    sx = e->scaleX * e->scale;
    sy = e->scaleY * e->scale;
    if (e->flags & 0x4000) {
        x = -(e->vectorF8.x * sx);
        y = -(e->vectorF8.y * sy);
    } else {
        x = e->position.x - e->vectorF8.x * sx;
        y = e->position.y - e->vectorF8.y * sy;
    }
    z = e->position.z;
    w = e->width * sx;
    h = e->height * sy;
    if (w < 1.0f) w = 1.0f;
    if (h < 1.0f) h = 1.0f;
    u = e->u;
    v = e->v;
    tw = e->width;
    th = e->height;
    if (e->flags & 4) {
        if (e->flags & 2) {
            u0 = u + tw;
            v0 = v + th;
            u1 = u;
            v1 = v;
        } else {
            u0 = u + tw;
            v0 = v;
            u1 = u;
            v1 = v + th;
        }
    } else {
        if (e->flags & 2) {
            u0 = u;
            v0 = v + th;
            u1 = u + tw;
            v1 = v;
        } else {
            u0 = u;
            v0 = v;
            u1 = u + tw;
            v1 = v + th;
        }
    }
    GXBegin(0x80, 0, 4);
    GXPosition3f32(x, y, z);
    GXTexCoord2s16(u0, v0);
    GXPosition3f32(x + w, y, z);
    GXTexCoord2s16(u1, v0);
    GXPosition3f32(x + w, y + h, z);
    GXTexCoord2s16(u1, v1);
    GXPosition3f32(x, y + h, z);
    GXTexCoord2s16(u0, v1);
}
