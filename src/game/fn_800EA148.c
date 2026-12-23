/* Two angle helpers: fn_800EA148 snaps tiny matrix elements to zero, fn_800EA2D4 wraps an angle.
   fn_800EA148's pool (a double and 0.0f) ends 4 mod 8 and fn_800EA2D4's starts right after it. */
#include "game_math.h"

double fabs(double x);

#define SNAP(v) if (fabs(v) <= 1.1920929e-07f) (v) = 0.0f

void fn_800EA148(f32 (*m)[4])
{
    SNAP(m[0][0]);
    SNAP(m[0][1]);
    SNAP(m[0][2]);
    SNAP(m[0][3]);
    SNAP(m[1][0]);
    SNAP(m[1][1]);
    SNAP(m[1][2]);
    SNAP(m[1][3]);
    SNAP(m[2][0]);
    SNAP(m[2][1]);
    SNAP(m[2][2]);
    SNAP(m[2][3]);
}


f32 fn_800E9F74(f32 value, int mode);

f32 fn_800EA2D4(f32 value) {
    f32 angle = fn_800E9F74(value, 8);
    while (angle >= GAME_PI) angle -= GAME_TAU;
    while (angle <= -GAME_PI) angle += GAME_TAU;
    return angle;
}
