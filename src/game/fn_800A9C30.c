#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_800FE8C0(u8 *, s32, s32);
f32 fn_8019D704(void);

void fn_800A9C30(u8 *obj)
{
    int state;

    AT(f32, obj, 0xB0) -= lbl_803381B0->value52484;
    state = AT(u8, obj, 0x92);
    switch ((u8)state) {
    case 0:
        AT(u8, obj, 0x830) = 0;
        if ((s16)(AT(u16, obj, 0xFB4) = AT(u16, obj, 0xFB4) + 1) > 9) {
            AT(u16, obj, 0xFB4) = 0;
            fn_800FE8C0(obj, AT(u8, obj, 0xFA8), AT(u8, obj, 0xFA9));
            return;
        }
        AT(u8, obj, 0x92) = state + 1;
        AT(f32, obj, 0xB0) = 30.0f;
    case 1:
        if (AT(f32, obj, 0xB0) < 0.0f) {
            AT(u8, obj, 0x830) = 0;
            if (AT(s16, obj, 0xFAC) <= 0) {
                fn_800FE8C0(obj, 3, 0);
            } else {
                fn_800FE8C0(obj, AT(u8, obj, 0xFA8), AT(u8, obj, 0xFA9));
            }
        }
        break;
    }
    AT(f32, obj, 0x68) += fn_8019D704() * 50.0f;
}
