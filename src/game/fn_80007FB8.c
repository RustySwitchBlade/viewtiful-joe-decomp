#include "game.h"

s32 fn_80007FB8(s32 unused, s32 value) {
    register s32 v __asm__("r3") = value;
    if (v != -3) {
        if (v < -3) return v;
        if (v > 0) return v;
        if (v < -1) return v;
        return 0;
    }
    return -3;
}
