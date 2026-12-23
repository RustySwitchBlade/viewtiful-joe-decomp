#include "game.h"

/* Wraps a into [-period/2, period/2] */
f32 fn_80032EF8(f32 a) {
    f32 p = lbl_803381B0->period;
    f32 lim = p * 0.5f;
    for (;;) {
        if (a > lim) {
            a -= p;
        } else if (a < -lim) {
            a += p;
        } else {
            return a;
        }
    }
}
