/* The Dolphin SDK's MTX library, quat.c: quaternions. The game's binary contains two of its
   functions. */
#include <dolphin/mtx/quat.h>
#include <dolphin/mtx/mtx.h>
#include <dolphin/os/OS.h>

/* Four doubles (0.5, 3.0, 0.5, 3.0) sit between vec.c's constants and this file's
   (0x80339660..0x80339680) and nothing refers to them: the unused sqrt constants of some
   object here whose functions were all dropped, or of vec.c. Which is not known. They are
   kept in this file so the section is whole. */
#pragma push
#pragma force_active on
const f64 __mtx_orphan_sqrt_half_0 = 0.5;
const f64 __mtx_orphan_sqrt_three_0 = 3.0;
const f64 __mtx_orphan_sqrt_half_1 = 0.5;
const f64 __mtx_orphan_sqrt_three_1 = 3.0;
#pragma pop

extern f32 acosf(f32 x);
extern f32 sinf(f32 x);
extern f64 __frsqrte(f64 x);

/* sqrtf as math.h has it, with its two constants written as literals so that they are
   part of this file's pool. */
static inline f32 __quat_sqrtf(f32 x) {
    volatile f32 y;

    if (x > 0.0f) {
        f64 guess = __frsqrte((f64)x);

        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        y = (f32)(x * guess);
        return y;
    }
    return x;
}

/* The original's constant pool (0x80339680..0x803396D0) is laid out by the whole library
   file, including functions the linker dropped. Its start is 1e-5f, 0.0f, 0.5, 3.0, 1.0f:
   the order a normalize function uses them, which puts 0.0f and sqrtf's two doubles ahead
   of the 1.0f that C_QUATMtx would otherwise use first. A constant shared with a function
   that survives keeps the place the earlier function gave it. So C_QUATNormalize is here,
   written as the public SDK reconstructions have it. Our link drops it, as the original's
   did, and nothing can check its body; only the order of the constants it leaves behind is
   checked. Its 1e-5f goes with it, so that one is a named global. */
#pragma push
#pragma force_active on
const f32 __quat_epsilon = 0.00001f;
#pragma pop

void C_QUATNormalize(const Quaternion* src, Quaternion* unit) {
    f32 mag;

    mag = (src->x * src->x) + (src->y * src->y) + (src->z * src->z) + (src->w * src->w);
    if (mag >= 0.00001f) {
        mag = 1.0f / __quat_sqrtf(mag);
        unit->x = src->x * mag;
        unit->y = src->y * mag;
        unit->z = src->z * mag;
        unit->w = src->w * mag;
    } else {
        unit->x = unit->y = unit->z = unit->w = 0.0f;
    }
}

void C_QUATMtx(Quaternion* r, const Mtx m) {
    f32 tr;
    f32 s;
    s32 i;
    s32 j;
    s32 k;
    s32 nxt[3] = {1, 2, 0};
    f32 q[3];

    tr = m[0][0] + m[1][1] + m[2][2];
    if (tr > 0.0f) {
        s = (f32)__quat_sqrtf(tr + 1.0f);
        r->w = s * 0.5f;
        s = 0.5f / s;
        r->x = (m[2][1] - m[1][2]) * s;
        r->y = (m[0][2] - m[2][0]) * s;
        r->z = (m[1][0] - m[0][1]) * s;
    } else {
        i = 0;
        if (m[1][1] > m[0][0]) {
            i = 1;
        }
        if (m[2][2] > m[i][i]) {
            i = 2;
        }
        j = nxt[i];
        k = nxt[j];
        s = (f32)__quat_sqrtf((m[i][i] - (m[j][j] + m[k][k])) + 1.0f);
        q[i] = s * 0.5f;
        if (s != 0.0f) {
            s = 0.5f / s;
        }
        r->w = (m[k][j] - m[j][k]) * s;
        q[j] = (m[i][j] + m[j][i]) * s;
        q[k] = (m[i][k] + m[k][i]) * s;
        r->x = q[0];
        r->y = q[1];
        r->z = q[2];
    }
}

/* A constant of a dropped function (the paired-single normalize's 3.0f). */
#pragma push
#pragma force_active on
const f32 __quat_three = 3.0f;
#pragma pop

void C_QUATSlerp(const Quaternion* p, const Quaternion* q, Quaternion* r, f32 t) {
    f32 theta;
    f32 sin_th;
    f32 cos_th;
    f32 tp;
    f32 tq;

    cos_th = p->x * q->x + p->y * q->y + p->z * q->z + p->w * q->w;
    tq = 1.0f;
    if (cos_th < 0.0f) {
        cos_th = -cos_th;
        tq = -tq;
    }
    if (cos_th <= 0.99999f) {
        theta = acosf(cos_th);
        sin_th = sinf(theta);
        tp = sinf((1.0f - t) * theta) / sin_th;
        tq *= sinf(t * theta) / sin_th;
    } else {
        tp = 1.0f - t;
        tq = tq * t;
    }
    r->x = tp * p->x + tq * q->x;
    r->y = tp * p->y + tq * q->y;
    r->z = tp * p->z + tq * q->z;
    r->w = tp * p->w + tq * q->w;
}

/* Two more constants of dropped functions (2.0f and -0.25f), then the constants of two sqrt
   inlines from math.h that nothing in the file calls, as in the other SDK files. */
#pragma push
#pragma force_active on
const f32 __quat_two = 2.0f;
const f32 __quat_minus_quarter = -0.25f;
const f64 __quat_sqrt_half_0 = 0.5;
const f64 __quat_sqrt_three_0 = 3.0;
const f64 __quat_sqrt_half_1 = 0.5;
const f64 __quat_sqrt_three_1 = 3.0;
#pragma pop
