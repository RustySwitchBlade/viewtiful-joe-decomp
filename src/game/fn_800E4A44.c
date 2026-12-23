/* fn_800E4A44, fn_800E4B58 and fn_800E4BC4 were one file: their pools run back to back from
   0x80201EA8 with the three unused words between them. */
#include "game.h"

typedef struct Quat { f32 x, y, z, w; } Quat;

s32 fn_800E442C(Quat *out, void *track, s32 a, s32 b, s32 c);
void C_QUATSlerp(Quat *p, Quat *q, Quat *r, f32 t);

s32 fn_800E4A44(Quat *out, void *track, void *next, s32 a, s32 b, s32 c, s32 blend)
{
    Quat from;
    Quat to;
    f32 t;

    if (!fn_800E442C(&from, track, a, b, c)) {
        return 0;
    }
    t = (f32)(0xFF - blend) / 255.0f;
    if (blend != 0 && next != 0) {
        if (!fn_800E442C(&to, next, a, b, c)) {
            return 0;
        }
        C_QUATSlerp(&from, &to, out, 1.0f - t);
    } else {
        out->x = from.x;
        out->y = from.y;
        out->z = from.z;
        out->w = from.w;
    }
    return 1;
}

/* Three words nothing references, between this pool and fn_800E4BC4's: most likely the
   pool of a function the original linker stripped. */
const f32 lbl_80201EB8[3] __attribute__((section(".rodata"))) = {1.0f, 1e-6f, 1.5707964f};

f32 fn_800E4BC4(f32 *, f32 *, f32);

void fn_800E4B58(f32 *from, f32 *to, f32 amount, f32 *out)
{
    out[0] = fn_800E4BC4(&from[0], &to[0], amount);
    out[1] = fn_800E4BC4(&from[1], &to[1], amount);
    out[2] = fn_800E4BC4(&from[2], &to[2], amount);
}

f32 fn_800E4BC4(f32 *from, f32 *to, f32 amount)
{
    return *from * (1.0f - amount) + *to * amount;
}
