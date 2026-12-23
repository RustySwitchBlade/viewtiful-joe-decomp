#include "game.h"

void fn_8012A0E4(s32, s32);

typedef struct View0 { u8 pad0[0xA74]; s32 vA74; u8 padA78[0x51A14]; f32 v5248C; } View0;
void fn_80115A04(void) {
    fn_8012A0E4(0, 0);
    lbl_803381B0->pad52432[0] = 1;
    ((View0 *)lbl_803381B0)->vA74 = (s32) (((View0 *)lbl_803381B0)->vA74 | 0x20000000);
    ((View0 *)lbl_803381B0)->v5248C = (f32) 3.0f;
}
