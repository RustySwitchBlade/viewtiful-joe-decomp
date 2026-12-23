#include "game.h"

void PSVECSubtract(s32, s32, s32);
void fn_800FE8C0(s32, s32, s32);

typedef struct View0 { u8 pad0[0x40]; s32 v40; u8 pad44[0xBC]; s16 v100; } View0;
typedef struct View1 { u8 pad0[0xA4]; f32 vA4; u8 padA8[0x700]; s32 v7A8; u8 pad7AC[0x84]; u8 v830; u8 pad831[0x185]; s16 v9B6; } View1;
typedef struct View2 { u8 pad0[0x28]; s32 v28; } View2;
s32 fn_800A7EF8(void *arg0) {
    s32 temp_r4;
    void *temp_r9;

    temp_r9 = arg0 + 0x5E8;
    if ((s16) ((View0 *)temp_r9)->v100 != 0) {
        if ((s32) (((View1 *)arg0)->v9B6 & 6) != 0) {
            return 1;
        }
        temp_r4 = ((View2 *)((View0 *)temp_r9)->v40)->v28;
        if (temp_r4 == ((u8 *)&lbl_802C6280)) {
            PSVECSubtract(arg0 + 0x60, temp_r4 + 0x60, arg0 + 0x7AC);
            ((View1 *)arg0)->v9B6 = (s16) (((View1 *)arg0)->v9B6 | 6);
            ((View1 *)arg0)->vA4 = (f32) 0.0f;
            lbl_803381B0->value1BBC = 0.0f;
            lbl_803381B0->value1BC8 = -200.0f;
            lbl_803381B0->flagsA78 |= 0x800000;
            ((View1 *)arg0)->v830 = 0xFF;
            ((View1 *)arg0)->v7A8 = (s32) (((View1 *)arg0)->v7A8 | 0x10);
            fn_800FE8C0(arg0, 1, 7);
            return 1;
        }
        goto block_5;
    }
block_5:
    return 0;
}
