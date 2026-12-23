#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_8018A744(u8 *, s32);
void fn_8012A1C0(s32);
s32 fn_8012A200(s32);
void fn_8012A0E4(s32, s32);
void fn_800FE8C0(u8 *, s32, s32);

void fn_80144598(u8 *obj)
{
    switch (AT(u8, obj, 0x91)) {
    case 0:
        fn_8018A744(obj, 1);
        AT(u8, obj, 0x91)++;
        break;
    case 1:
        if (AT(u8, lbl_803381B0, 0xC8C) == 1) {
            fn_8012A1C0(0);
        }
        AT(u8, obj, 0x91)++;
        break;
    case 2:
        if (AT(u8, lbl_803381B0, 0xC8C) == 1) {
            if (fn_8012A200(0)) {
                if (AT(u8, lbl_803381B0, 0xC8C) == 1) {
                    fn_8012A0E4(0, 10);
                }
                fn_800FE8C0(obj, 0, 0);
            }
        } else {
            fn_800FE8C0(obj, 0, 0);
        }
        break;
    }
}
