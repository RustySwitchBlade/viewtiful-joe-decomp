#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

extern u8 lbl_802D95C0[];
s32 fn_8012032C(s32, u16, s32);

s32 fn_80129D10(s32 kind, u16 id)
{
    u8 *sound = lbl_802D95C0;
    Game *game = lbl_803381B0;
    u8 *player = (u8 *)&lbl_802C6280;
    AT(u16, sound, 0x48) = 0;
    if (AT(u32, game, 0x574) & 0x08000000) return 0;
    if (kind == 0 && id <= 0x81) {
        if (!(AT(u32, game, 0xAA4) & 0x40000000)) goto quiet;
        id += 200;
    }
    if (!(AT(u32, lbl_803381B0, 0xAA4) & 0x40000000)) {
    quiet:
        sound[0x3F] = 0;
        AT(u16, sound, 0x48) |= 0x20;
    }
    if (!(AT(u32, player, 0x174) & 0x80)) {
        sound[0x40] = 0;
        AT(u16, sound, 0x48) |= 0x40;
    }
    return fn_8012032C(kind, id, 0);
}
