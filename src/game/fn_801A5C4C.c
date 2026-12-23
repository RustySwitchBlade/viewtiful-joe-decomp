#include "game.h"

typedef GameVec3 Vec;
f32 sqrtf(f32);

/* Moves `out` to a point on the line from `from` towards `to`, when their distance is
   outside [base * low, base * high]: the distance is clamped to that range and then pulled
   back towards `base` by `blend`. Inside the range `out` is left alone. */
void fn_801A5C4C(Vec *from, Vec *to, Vec *out, f32 base, f32 high, f32 low, f32 blend)
{
    Vec delta;
    f32 length;
    s32 clamped;
    delta.x = to->x - from->x;
    delta.y = to->y - from->y;
    delta.z = to->z - from->z;
    length = sqrtf(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
    clamped = 0;
    if (length > base * high) {
        length = base * high;
        clamped = 1;
    }
    if (length < base * low) {
        length = base * low;
        clamped = 1;
    }
    if (clamped) {
        length = base + (length - base) * (1.0f - blend);
        fn_800EA3D0(&delta, &delta);
        out->x = from->x + delta.x * length;
        out->y = from->y + delta.y * length;
        out->z = from->z + delta.z * length;
    }
}
