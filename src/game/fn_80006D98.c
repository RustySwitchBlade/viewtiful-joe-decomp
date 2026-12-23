#include "game.h"

void fn_80006D98(f32 a, f32 b, f32 c) {
    Game* g = lbl_803381B0;
    f32 d = __builtin_fabsf(g->sub->val - a);
    if (d > b) {
        g->out = 0.0f;
    } else {
        g->out = c * (b - d) / b;
    }
}
