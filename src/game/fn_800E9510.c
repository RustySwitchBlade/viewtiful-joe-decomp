#include "game_math.h"

f32 fn_800E9510(const GameTransform* a, const GameTransform* b) {
    f32 angle = fn_800E91BC(&a->position, &b->position) - a->rotation.y;
    while (angle >= GAME_PI) angle -= GAME_TAU;
    while (angle <= -GAME_PI) angle += GAME_TAU;
    return angle;
}
