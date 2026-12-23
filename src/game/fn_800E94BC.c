#include "game_math.h"

/* Return a signed step toward the target, limited to maxStep. */
f32 fn_800E94BC(f32 current, f32 target, f32 maxStep) {
    f32 delta = target - current;
    f32 step = maxStep;
    if (delta > 0.0f) {
        if (delta < step) step = delta;
    } else if (delta > -step) {
        step = -delta;
    }
    if (delta >= 0.0f) return step;
    return -step;
}
