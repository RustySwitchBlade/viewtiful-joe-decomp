#include "game_math.h"

f32 fn_800EA2D4(f32 value);

f32 fn_800E9CF8(f32 first, f32 second) {
    f32 difference = first - second;
    if (difference <= -GAME_PI) difference += GAME_TAU;
    if (difference >= GAME_PI) difference -= GAME_TAU;
    return fn_800EA2D4(difference);
}
