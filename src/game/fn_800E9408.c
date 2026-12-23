#include "game_math.h"

/* Return a signed step toward the target, limited to maxStep. */
f32 fn_800E9408(f32 current, f32 target, f32 maxStep) {
    f32 delta = target - current;
    /* Preserve ProDG's return-register use during the clamp comparisons. */
    register f32 step __asm__("fr1") = maxStep;
    while (delta >= GAME_PI) delta -= GAME_TAU;
    while (delta <= -GAME_PI) delta += GAME_TAU;
    if (delta > 0.0f) {
        if (delta < step) step = delta;
    } else if (delta > -step) {
        step = -delta;
    }
    if (delta >= 0.0f) return step;
    return -step;
}
