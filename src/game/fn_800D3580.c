#include "game.h"

void memset();

typedef struct View0 { u8 pad0[0x8]; s32 v8; } View0;
void fn_800D3580(void) {
    register u8 *temp_r30 asm("r30");
    u8 *var_r31;

    var_r31 = &lbl_803381B0->pad1DD0[0x5056C];
    do {
        temp_r30 = var_r31;
        memset(temp_r30, 0, 0x10);
        var_r31 -= 0x10;
        ((View0 *)temp_r30)->v8 = var_r31;
    } while (temp_r30 > &lbl_803381B0->pad1DD0[0x4C41C]);
    ((View0 *)temp_r30)->v8 = NULL;
}
