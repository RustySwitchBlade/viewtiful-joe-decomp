#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct Overlay8248 {
    u8 pad0[0x108];
    s16 timer108;
    u8 pad10A[0x148 - 0x10A];
    f32 scroll148;
    f32 scroll14C;
    f32 scroll150;
    f32 scroll154;
    f32 drift158;
    f32 drift15C;
} Overlay8248;

extern Overlay8248 *lbl_80338248;

void fn_801AE3D8(void)
{
    lbl_80338248->scroll148 += 0.002f;
    lbl_80338248->scroll14C += 0.0001f;
    lbl_80338248->scroll150 += 0.001f;
    lbl_80338248->scroll154 += 0.0002f;
    if (lbl_80338248->scroll148 > 1.0f) {
        lbl_80338248->scroll148 = 0.0f;
    }
    if (lbl_80338248->scroll14C > 1.0f) {
        lbl_80338248->scroll14C = 0.0f;
    }
    if (lbl_80338248->scroll150 > 1.0f) {
        lbl_80338248->scroll150 = 0.0f;
    }
    if (lbl_80338248->scroll154 > 1.0f) {
        lbl_80338248->scroll154 = 0.0f;
    }
    lbl_80338248->drift158 += (AT(f32, lbl_803381B0, 0x1AD4) - AT(f32, lbl_803381B0, 0x1ABC)) / 1000.0f;
    lbl_80338248->drift15C += (AT(f32, lbl_803381B0, 0x1AD4) - AT(f32, lbl_803381B0, 0x1ABC)) / 1500.0f;
    if (++lbl_80338248->timer108 > 180) {
        lbl_80338248->timer108 = 180;
    }
}
