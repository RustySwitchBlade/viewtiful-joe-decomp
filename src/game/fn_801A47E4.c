#include "game.h"

typedef GameVec3 Vec;
void PSVECAdd(Vec *, Vec *, Vec *);
void PSVECScale(Vec *, Vec *, f32);
void PSVECSubtract(Vec *, Vec *, Vec *);
f32 fn_800DEFE4(Vec *, void *, void *, Vec *, s32);
void fn_8019D768(Vec, Vec *);

s32 fn_801A47E4(Vec *point, f32 distance)
{
    Vec screen;
    Vec near;
    if (*(u32 *)((u8 *)lbl_803381B0 + 0xA70) & 0x1000) return 0;
    if (distance >= fn_800DEFE4(point, &lbl_803381B0->position19E8, &lbl_803381B0->position1AB8, &near, 1)) return 0;
    PSVECSubtract(&near, point, &near);
    fn_800EA3D0(&near, &near);
    PSVECScale(&near, &near, distance);
    PSVECAdd(&near, point, &near);
    fn_8019D768(near, &screen);
    if (screen.x > 522.0f || screen.x < -10.0f || screen.y > 458.0f || screen.y < -10.0f) return 1;
    return 0;
}
