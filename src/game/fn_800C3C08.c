#include "game.h"
#include "game_math.h"

typedef f32 Mtx[3][4];
typedef f32 Mtx44[4][4];
typedef struct { Mtx m; } MtxCopy;

/* The effect record (0x388 bytes): only the fields used here. */
typedef struct Effect {
    u8 pad0[0x10];
    Mtx matrix;              /* 0x10 */
    GameVec3 position;       /* 0x40 */
    u8 pad4C[0x74 - 0x4C];
    GameVec3 rotation;       /* 0x74 */
    u8 pad80[0x8C - 0x80];
    f32 (*matrix8C)[4];      /* 0x8C: a low byte of 0xFD selects the orthographic projection */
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
    u8 pad23C[0x25C - 0x23C];
    f32 (*matrix25C)[4];     /* 0x25C */
} Effect;

typedef struct CameraView {
    u8 pad0[0x19E8];
    GameVec3 eye;            /* 0x19E8 */
    u8 pad19F4[0x1A18 - 0x19F4];
    Mtx44 projection;        /* 0x1A18 */
    Mtx view;                /* 0x1A58 */
} CameraView;
#define CAMERA ((CameraView *)lbl_803381B0)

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

void GXSetCullMode(s32);
void PSMTXIdentity(Mtx);
void PSMTXConcat(Mtx, Mtx, Mtx);
u32 PSMTXInverse(Mtx, Mtx);
void PSMTXTranspose(Mtx, Mtx);
void PSMTXRotRad(Mtx, char, f32);
void PSMTXMultVec(Mtx, GameVec3 *, GameVec3 *);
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
void fn_800F89C4(Mtx, GameVec3);
void *fn_800C418C(s32);
void fn_800C45D4(Effect *);

/* Draws one effect as a textured quad. Its matrix is built from rotation and position; in the perspective
   case the optional matrices 8C and 25C and the camera view are applied, with vector230, turned about y by
   the angle to the camera eye, added as an offset. There, with flag 0x80 clear, only the rotation about z
   is kept. Flags 4 and 2 swap the texture coordinates in u and v. */
void fn_800C3C08(Effect *e)
{
    Mtx44 projection;
    Mtx normal;
    GameVec3 rotation;
    GameVec3 at;
    Mtx turn;
    f32 x, y, z, w, h;
    f32 sx, sy;
    s16 u, v, tw, th;
    s16 u0, v0, u1, v1;

    GXSetCullMode(0);
    PSMTXIdentity(e->matrix);
    fn_800F89C4(e->matrix, e->rotation);
    e->matrix[0][3] = e->position.x;
    e->matrix[1][3] = e->position.y;
    e->matrix[2][3] = e->position.z;
    if ((u8)(u32)e->matrix8C == 0xFD) {
        C_MTXOrtho(projection, 0.0f, 448.0f, 0.0f, 512.0f, 0.0f, -100.0f);
        GXSetProjection(projection, 1);
    } else {
        GXSetProjection(CAMERA->projection, 0);
        *(MtxCopy *)turn = *(MtxCopy *)e->matrix;
        if (e->flags & 0x10) PSMTXConcat(e->matrix8C, e->matrix, turn);
        if (e->flags & 0x40) PSMTXConcat(e->matrix25C, e->matrix, turn);
        at.x = turn[0][3];
        at.y = turn[1][3];
        at.z = turn[2][3];
        rotation.y = fn_800E91BC(&at, &CAMERA->eye);
        rotation.x = 0.0f;
        rotation.z = 0.0f;
        fn_800F89C4(turn, rotation);
        rotation.x = e->vector230.x;
        rotation.y = e->vector230.y;
        rotation.z = e->vector230.z;
        PSMTXMultVec(turn, &rotation, &rotation);
        PSMTXIdentity(turn);
        turn[0][3] = rotation.x;
        turn[1][3] = rotation.y;
        turn[2][3] = rotation.z;
        if (e->flags & 0x10) PSMTXConcat(e->matrix8C, e->matrix, e->matrix);
        if (e->flags & 0x40) PSMTXConcat(e->matrix25C, e->matrix, e->matrix);
        PSMTXConcat(turn, e->matrix, e->matrix);
        PSMTXConcat(CAMERA->view, e->matrix, e->matrix);
        if (!(e->flags & 0x80)) {
            Mtx save;
            save[0][3] = e->matrix[0][3];
            save[1][3] = e->matrix[1][3];
            save[2][3] = e->matrix[2][3];
            PSMTXIdentity(e->matrix);
            PSMTXRotRad(e->matrix, 'z', e->rotation.z);
            e->matrix[0][3] = save[0][3];
            e->matrix[1][3] = save[1][3];
            e->matrix[2][3] = save[2][3];
        }
    }
    PSMTXInverse(e->matrix, normal);
    PSMTXTranspose(normal, normal);
    fn_800EA148(normal);
    fn_800EA148(e->matrix);
    GXLoadNrmMtxImm(normal, 0);
    GXLoadPosMtxImm(e->matrix, 0);
    GXSetCurrentMtx(0);
    fn_800C418C(e->texture);
    fn_800C45D4(e);
    if (e->flags & 0x2000) {
        GXSetAlphaCompare(4, 0x80, 1, 4, 0x80);
    } else {
        GXSetAlphaCompare(4, 1, 1, 4, 1);
    }
    GXSetBlendMode(e->blendMode >> 24, (e->blendMode >> 16) & 0xFF, (e->blendMode >> 8) & 0xFF, e->blendMode & 0xFF);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(13, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 13, 1, 3, 8);
    sx = e->scaleX * e->scale;
    sy = e->scaleY * e->scale;
    x = -e->vectorF8.x * sx;
    y = e->vectorF8.y * sy;
    z = -e->vectorF8.z * e->scale;
    w = e->width * sx;
    h = e->height * sy;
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
    GXPosition3f32(x + w, y - h, z);
    GXTexCoord2s16(u1, v1);
    GXPosition3f32(x, y - h, z);
    GXTexCoord2s16(u0, v1);
}
