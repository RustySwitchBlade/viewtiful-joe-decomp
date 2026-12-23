#include "game_math.h"

int fn_800E95A8(const GameTransform* a, const GameTransform* b) {
    f32 angle = fn_800E91BC(&a->position, &b->position) - a->rotation.y;
    while (angle >= GAME_PI) angle -= GAME_TAU;
    while (angle <= -GAME_PI) angle += GAME_TAU;
    return !(angle < -1.5707963705062866f) && !(angle > 1.5707963705062866f);
}
