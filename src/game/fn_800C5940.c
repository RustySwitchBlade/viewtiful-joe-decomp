#include "game.h"
typedef struct Particle {
    u8 pad0[0x40];
    f32 v40;
    f32 v44;
    f32 v48;
    u8 pad4C[0xC];
    f32 v58;
    f32 v5C;
    f32 v60;
    f32 v64;
    u8 pad68[0x8];
    f32 v70;
    f32 v74;
    u8 pad78[0x8];
    f32 v80;
    u8 pad84[0x14];
    f32 v98;
    f32 v9C;
    f32 vA0;
    u8 padA4[0x4];
    f32 vA8;
    f32 vAC;
    f32 vB0;
    f32 vB4;
    f32 vB8;
    f32 vBC;
    f32 vC0;
    f32 vC4;
    u8 padC8[0x8];
    u32 flagsD0;
    u8 padD4[0x3];
    u8 vD7;
    u8 padD8[0x2C];
    f32 v104;
    u8 pad108[0x145];
    u8 v24D;
    u8 pad24E[0x2];
    f32 v250;
    f32 v254;
} Particle;
void PSVECScale(void *in, GameVec3 *out, f32 scale);
void PSVECAdd(void *a, void *b, void *out);
f64 __ieee754_pow(f64 x, f64 y);
s32 fn_800C4C4C(void *o);
void fn_800C5940(Particle *o) {
    GameVec3 scaled;
    s32 result;
    if (lbl_803381B0->value52478 != 1.0f && !(o->flagsD0 & 8)) {
        PSVECScale(&o->v58, &scaled, lbl_803381B0->value52478);
        PSVECAdd(&o->v40, &scaled, &o->v40);
        PSVECScale(&o->v64, &scaled, lbl_803381B0->value52478);
        PSVECAdd(&o->v58, &scaled, &o->v58);
        o->v5C += o->v70 * lbl_803381B0->value52478;
        PSVECScale(&o->v80, &scaled, lbl_803381B0->value52478);
        PSVECAdd(&o->v74, &scaled, &o->v74);
        o->v98 += o->v9C * lbl_803381B0->value52478;
        o->v9C *= __ieee754_pow(o->vA0, lbl_803381B0->value52478);
        o->vA8 *= __ieee754_pow(o->vB8, lbl_803381B0->value52478);
        o->vAC *= __ieee754_pow(o->vBC, lbl_803381B0->value52478);
        o->vB0 *= __ieee754_pow(o->vC0, lbl_803381B0->value52478);
        o->vB4 *= __ieee754_pow(o->vC4, lbl_803381B0->value52478);
    } else {
        PSVECAdd(&o->v40, &o->v58, &o->v40);
        PSVECAdd(&o->v58, &o->v64, &o->v58);
        o->v5C += o->v70;
        PSVECAdd(&o->v74, &o->v80, &o->v74);
        o->v98 += o->v9C;
        o->v9C *= o->vA0;
        o->vA8 *= o->vB8;
        o->vAC *= o->vBC;
        o->vB0 *= o->vC0;
        o->vB4 *= o->vC4;
    }
    if (o->flagsD0 & 0x00400000) {
        o->v44 = *(f32 *)((u8 *)lbl_803381B0 + 0x52424) + 5.0f;
    }
    result = fn_800C4C4C(o);
    if (result == 1) {
        o->flagsD0 |= 1;
    }
    if (result == 2) {
        f32 zero;
        f32 limit;
        if (o->flagsD0 & 0x8000) {
            o->flagsD0 |= 1;
        }
        limit = o->v254;
        zero = 0.0f;
        if (limit != zero) {
            o->v250 += lbl_803381B0->value52478;
            if (o->v250 >= limit) {
                o->vD7 = o->v24D;
                o->v250 = zero;
                o->v104 = zero;
            }
        }
    }
}
