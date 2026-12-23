#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_80154758(void)
{
    u8 *g = (u8 *)lbl_803381B0;
    u8 *player = (u8 *)&lbl_802C6280;
    u8 *e;
    f32 d;

    for (e = AT(u8 *, g, 0x4); e < AT(u8 *, g, 0x4) + AT(s32, g, 0x38) * 0x1270; e += 0x1270) {
        if (!(AT(u32, e, 0x8C) & 7)) {
            continue;
        }
        if (AT(u8, e, 0x94) == 9) {
            if (!(AT(u32, e, 0xB7C) & 0x40000000)) {
                continue;
            }
        } else if (AT(s32, e, 0xB7C) >= 0) {
            d = AT(f32, player, 0x188) - AT(f32, e, 0x188);
            if (!((d < 0.0f ? -d : d) > 2000.0f)) {
                if (AT(s32, e, 0x250) != 0) {
                    continue;
                }
                d = AT(f32, player, 0x18C) - AT(f32, e, 0x18C);
                if (!((d < 0.0f ? -d : d) > 2000.0f)) {
                    continue;
                }
            }
        }
        AT(u32, e, 0x7A8) |= 0x80000000;
    }
}
