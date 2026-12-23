#include "game.h"

void fn_800A3F44(s32, s32);
void fn_800FE8C0(s32, s32, s32);
extern f32 lbl_801FD30C[];

typedef struct View0 { u8 pad0[0xA4]; f32 vA4; u8 padA8[0x788]; u8 v830; } View0;
void fn_800817D4(void *arg0) {
    ((View0 *)arg0)->v830 = 0;
    fn_800A3F44(arg0, 0x1E);
    fn_800FE8C0(arg0, 1, 0);
    ((View0 *)arg0)->vA4 = (f32) lbl_801FD30C[0];
    lbl_803381B0->flagsA90 |= 0x80000000;
}
