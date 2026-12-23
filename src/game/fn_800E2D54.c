#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct Counts {
    u8 pad0[0x7BA];
    s16 first[7];
    s16 used[7];
} Counts;

s32 fn_800E2BD4(f32, f32, f32, s16, s32, s32, s32);

s32 fn_800E2D54(f32 x, f32 y, f32 z, s32 a, s32 b, s32 c)
{
    Counts *game = (Counts *)lbl_803381B0;
    s32 area = AT(s8, game, 0xC8D);
    s32 result;
    if ((AT(u32, game, 0xC8C) & 0xFFFF0000) == 0x03030000) area = 0;
    if (game->first[area] + game->used[area] > 0x7F) return 0;
    result = fn_800E2BD4(x, y, z, game->first[area] + game->used[area], a, b, c);
    game->used[area]++;
    return result;
}
