#include "game.h"

extern f32 lbl_8020285C[];

void fn_800F1BFC(void *arg0) {
    (*(f32 *)((u8 *)arg0 + 0x74)) = (f32) ((lbl_803381B0->value52478 * lbl_8020285C[0]) + (*(f32 *)((u8 *)arg0 + 0x74)));
}
