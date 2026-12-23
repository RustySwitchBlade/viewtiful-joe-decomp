#include "game.h"

typedef struct Matrix {
    f32 m[3][4];
} Matrix;

typedef struct SpinParams {
    u8 pad0[0xC];
    u16 angle;
} SpinParams;

typedef struct Spinner {
    u8 pad0[0x40];
    GameVec3 position;
    u8 pad4C[0x58];
    u8 state;
    u8 padA5[0x6F];
    SpinParams params;
} Spinner;

u16 fn_8019D630(void);
void fn_800C5758(Spinner *);
void PSMTXRotRad(Matrix *m, char axis, f32 rad);
void PSMTXMultVec(Matrix *m, GameVec3 *src, GameVec3 *dst);

void fn_800CDCD4(Spinner *spinner)
{
    f32 dt = lbl_803381B0->value52484;
    SpinParams *params = &spinner->params;
    GameVec3 v;
    Matrix rotation;

    if (spinner->state == 0) {
        params->angle = fn_8019D630();
    }
    fn_800C5758(spinner);
    params->angle = params->angle + dt * 20.0f;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 10.0f;
    PSMTXRotRad(&rotation, 'y', params->angle * 3.1415927f / 180.0f);
    PSMTXMultVec(&rotation, &v, &v);
    spinner->position.x = v.x * dt + spinner->position.x;
    spinner->position.y = v.y * dt + spinner->position.y;
    spinner->position.z = v.z * dt + spinner->position.z;
}
