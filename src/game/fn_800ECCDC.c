#include "game.h"


typedef struct View0 { u8 pad0[0x68]; f32 v68; u8 pad6C[0x20]; s32 v8C; u8 pad90[0x1]; u8 v91; u8 pad92[0x722]; f32 v7B4; } View0;
typedef struct View1 { u8 pad0[0x5248C]; f32 v5248C; } View1;
void fn_800ECCDC(void *arg0) {
    f32 temp_f0;
    f32 temp_f11;
    f32 temp_f12;
    u8 temp_r0;

    temp_r0 = ((View0 *)arg0)->v91;
    temp_f0 = lbl_803381B0->value52484;
    switch ((s32) temp_r0) {
    case 0:
        break;
    case 1:
        temp_f11 = ((View0 *)arg0)->v7B4;
        ((View0 *)arg0)->v8C = (s32) (((View0 *)arg0)->v8C | 0x40);
        ((View0 *)arg0)->v68 = (f32) (((View0 *)arg0)->v68 - (temp_f11 * temp_f0));
        if (temp_f11 < (((View1 *)lbl_803381B0)->v5248C + 10.0f)) {
            ((View0 *)arg0)->v7B4 = (f32) (temp_f11 + 0.2f);
        }
        if ((((View0 *)arg0)->v68 <= 10400.0f)) {
            ((View0 *)arg0)->v68 = (f32) (18400.0f - (10400.0f - ((View0 *)arg0)->v68));
            return;
        }
        return;
    case 2:
        temp_f12 = ((View0 *)arg0)->v7B4;
        ((View0 *)arg0)->v8C = (s32) (((View0 *)arg0)->v8C | 0x40);
        ((View0 *)arg0)->v68 = (f32) (((View0 *)arg0)->v68 - (temp_f12 * temp_f0));
        if (temp_f12 > 0.2f) {
            ((View0 *)arg0)->v7B4 = (f32) (temp_f12 - 0.2f);
        } else {
            ((View0 *)arg0)->v91 = 0U;
        }
        if (((View0 *)arg0)->v68 < 10400.0f) {

            ((View0 *)arg0)->v68 = (f32) (18400.0f - (10400.0f - ((View0 *)arg0)->v68));
            return;
        }
        break;
    }
}
