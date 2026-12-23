#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_800C49D4(void *);

void fn_800C7954(void *effect)
{
    u8 *player = (u8 *)&lbl_802C6280;
    u8 *cell = (u8 *)effect + 0x114;

    fn_800C49D4(effect);
    AT(u32, effect, 0xD0) |= 0x80000;
    AT(f32, effect, 0x40) += AT(f32, player, 0x28A8);
    if (AT(f32, effect, 0x40) <= -128.0f) {
        AT(f32, effect, 0x40) = 640.0f;
    } else if (AT(f32, effect, 0x40) >= 640.0f) {
        AT(f32, effect, 0x40) = -128.0f;
    }
    if (cell[0x10]) {
        AT(f32, effect, 0x44) = AT(f32, cell, 0x8) - AT(s16, player, 0x28AC);
    } else {
        AT(f32, effect, 0x44) = AT(f32, cell, 0x8) + AT(s16, player, 0x28AC);
    }
    AT(u8, effect, 0xA4) = 1;
}
