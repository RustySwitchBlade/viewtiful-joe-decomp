#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

s32 fn_80129D10(s32, u16);

void fn_8007534C(u8 *entity)
{
    Game *game = lbl_803381B0;
    u8 *player = (u8 *)&lbl_802C6280;
    if ((AT(u32, game, 0xC8C) & 0xFFFF0000) != 0x04010000) return;
    if (AT(s32, entity, 0x304) == AT(s32, player, 0x30C) && AT(f32, player, 0x64) == AT(f32, player, 0x2D4)) {
        AT(u32, game, 0xA90) |= 0x80000000;
    } else {
        AT(u32, lbl_803381B0, 0xA90) &= 0x7FFFFFFF;
    }
    if (AT(s16, entity, 0x9C) == 0 && AT(s32, lbl_803381B0, 0xA90) < 0) fn_80129D10(1, 8);
    if (AT(s32, lbl_803381B0, 0xA90) < 0) {
        AT(s16, entity, 0x9C) = 1;
    } else {
        AT(s16, entity, 0x9C) = 0;
    }
}
