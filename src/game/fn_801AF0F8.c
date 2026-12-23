#include "game.h"
typedef f32 Mtx[3][4];
void fn_8000A76C(s32);
f32 fn_800EA2D4(f32 value);
void fn_800E2288(void);
void fn_801A94E0(void);
void fn_801A9614(s32, s32, s32, s32, s32, s32);
void fn_801A9AE4(s32, s32, s32, s32, s32, s32, s32, s32);
void fn_801A9BEC(s32, void *, u32, s32);
void PSMTXIdentity(Mtx);
void PSMTXTrans(Mtx, f32, f32, f32);
void PSMTXScale(Mtx, f32, f32, f32);
void PSMTXConcat(Mtx, Mtx, Mtx);
extern void *lbl_80338248;
extern f32 lbl_80337878;

/* The screen-effect work area: only the fields used here. */
typedef struct State {
    u8 pad0[0x4c];
    u8 texture[0x94 - 0x4c];
    Mtx matrix;
} State;
#define ST ((State *)lbl_80338248)

/* Copies the frame buffer into a texture and draws the whole screen with it. The texture matrix
   scales x by 0.1 about the middle and then shifts x by lbl_80337878, an angle that grows by one
   degree on each call and is kept between -pi and pi. */
void fn_801AF0F8(void)
{
    Mtx toCentre;
    Mtx fromCentre;
    Mtx shift;
    Mtx scale;

    fn_801A9BEC(4, ST->texture, 0x805c8000, 0);
    fn_8000A76C(0xff);
    fn_801A94E0();
    lbl_80337878 += 0.017453292f;
    lbl_80337878 = fn_800EA2D4(lbl_80337878);
    PSMTXTrans(shift, lbl_80337878, 0.0f, 1.0f);
    PSMTXTrans(toCentre, -0.5f, -0.5f, 1.0f);
    PSMTXScale(scale, 0.1f, 1.0f, 1.0f);
    PSMTXTrans(fromCentre, 0.5f, 0.5f, 1.0f);
    PSMTXIdentity(ST->matrix);
    PSMTXConcat(toCentre, ST->matrix, ST->matrix);
    PSMTXConcat(scale, ST->matrix, ST->matrix);
    PSMTXConcat(fromCentre, ST->matrix, ST->matrix);
    PSMTXConcat(shift, ST->matrix, ST->matrix);
    fn_801A9614(3, -1, 1, 0, 1, 0x80);
    fn_801A9AE4(0, 0, 0x200, 0x1c0, 0, 0, 0x100, 0x100);
    fn_800E2288();
}
