#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_800FE808(u8 *, f32, f32);
s32 fn_80005378(s32 x, s32 y, f32 f);
void fn_800FE8C0(u8 *, s32, s32);

void fn_8008D980(u8 *obj)
{
    f32 dt = lbl_803381B0->value52484;
    u8 *player = (u8 *)&lbl_802C6280;

    switch (AT(u8, obj, 0x92)) {
    case 0:
        AT(u8, obj, 0x830) = 0;
        AT(u32, obj, 0x8C) &= ~0x8000;
        AT(u8, obj, 0x7E7) = 2;
        AT(f32, obj, 0x7EC) = 18.0f;
        if (AT(f32, player, 0x68) > AT(f32, obj, 0x68)) {
            AT(f32, obj, 0x7F0) = -19.6f;
        } else {
            AT(f32, obj, 0x7F0) = 19.6f;
        }
        AT(u32, obj, 0x7E8) = 0x80000100;
        AT(u8, obj, 0x92)++;
    case 1:
        fn_800FE808(obj, AT(f32, obj, 0x7F0) * dt, AT(f32, obj, 0x70));
        if (AT(f32, obj, 0x64) <= AT(f32, obj, 0x2D4) && AT(u8, obj, 0x7E7) == 0) {
            fn_80005378(2, 12, 15.0f);
            fn_800FE8C0(obj, 1, 0);
        }
        break;
    }
}
