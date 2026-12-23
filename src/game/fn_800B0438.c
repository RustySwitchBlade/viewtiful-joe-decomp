#include "game.h"

/* Maps an angle in radians to one of eight 45-degree sectors. */
s32 fn_800B0438(f32 angle) {
    if (angle < -2.7488937f) {
        return 6;
    }
    if (angle < -1.9634955f) {
        return 5;
    }
    if (angle < -1.1780972f) {
        return 4;
    }
    if (angle < -0.3926991f) {
        return 3;
    }
    if (angle < 0.3926991f) {
        return 2;
    }
    if (angle < 1.1780972f) {
        return 1;
    }
    if (angle < 1.9634955f) {
        return 0;
    }
    if (angle < 2.7488937f) {
        return 7;
    }
    return 6;
}
