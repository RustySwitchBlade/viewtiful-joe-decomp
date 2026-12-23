#include "types.h"

/* Register bindings reproduce ProDG allocation; original source spelling is unknown. */
f32 fn_800E9E94(f32 startTangent, f32 start, f32 end, f32 endTangent, f32 t) {
    f32 square = t * t;
    register f32 twiceSquare __asm__("fr12") = 2.0f * t * t;
    f32 cube = square * t;
    f32 threeSquare = t * 3.0f * t;
    f32 one = 1.0f;
    register f32 negativeTwo __asm__("fr13") = -2.0f;
    f32 endWeight = cube - square;
    return (((t * negativeTwo * t * t) + threeSquare) * end)
         + ((endWeight * endTangent)
         + ((((twiceSquare * t) - threeSquare) + one) * start
         + (((cube - twiceSquare) + t) * startTangent)));
}
