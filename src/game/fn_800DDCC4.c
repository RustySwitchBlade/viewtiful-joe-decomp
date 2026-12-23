#include "game.h"
extern f32 fn_800E90A4(void);
s32 fn_800DDCC4(f32 a, f32 b) {
    register f32 left asm("fr31") = a;
    register f32 right asm("fr30") = b;
    f32 threshold = fn_800E90A4();
    __asm__ volatile("" : "+f"(left), "+f"(right));
    left = left + right;
    left = left * left;
    return threshold <= left;
}
