#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_8018A344(s32, s32);

void fn_80141DB8(u8 *entity)
{
    f32 step = AT(f32, lbl_803381B0, 0x52484);
    u8 state = entity[0x91];
    switch (state) {
    case 0:
        AT(f32, entity, 0xA4) += step;
        if (AT(f32, entity, 0xA4) > 60.0f) entity[0x91]++;
        break;
    case 1:
        fn_8018A344(1, 0);
        {
            Game *game = lbl_803381B0;
            AT(u32, game, 0xA80) |= 0xC0000;
            AT(u32, game, 0xA70) |= 8;
        }
        entity[0x91] = 0;
        entity[0x90] = state;
        break;
    }
}
