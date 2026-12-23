#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct { f32 x, y, z; } V3;
typedef f32 Mtx34[3][4];

void PSVECSubtract(V3 *, V3 *, V3 *);
f32 fn_800E906C(V3 *);
f32 fn_801B56C8(f32 y, f32 x);
f32 fn_800EA2D4(f32 value);
void PSMTXRotRad(Mtx34, char, f32);
u32 PSMTXInverse(Mtx34, Mtx34);
void PSMTXMultVec(Mtx34, V3 *, V3 *);

void fn_80005C8C(void)
{
    V3 d;
    V3 ang;
    Mtx34 m;
    u8 *cam = AT(u8 *, lbl_803381B0, 0x1DCC);
    Game *g;
    f32 len;

    PSVECSubtract(&AT(V3, lbl_803381B0, 0x19E8), &AT(V3, lbl_803381B0, 0x1AB8), &d);
    len = fn_800E906C(&d);
    g = lbl_803381B0;
    AT(f32, g, 0x1B64) = len;
    AT(V3, g, 0x1B34) = AT(V3, g, 0x1AB8);
    AT(V3, g, 0x1B40) = AT(V3, g, 0x1AB8);
    ang.y = fn_800EA2D4(fn_801B56C8(d.x, d.z));
    PSMTXRotRad(m, 'y', ang.y);
    PSMTXInverse(m, m);
    PSMTXMultVec(m, &d, &d);
    ang.x = fn_800EA2D4(-fn_801B56C8(d.y, d.z));
    ang.y -= AT(f32, cam, 0x214);
    ang.z = 0.0f;
    AT(V3, lbl_803381B0, 0x1B4C) = ang;
}
