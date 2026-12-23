#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

s32 fn_800E95A8(void *, void *);
f32 fn_800E90A4(void *, void *);

s32 fn_800FAC90(u8 *entity, u32 flags, f32 range)
{
    u8 *player = (u8 *)&lbl_802C6280;
    if (fn_800E95A8(entity, player) != 0 && fn_800E90A4(entity + 0x60, player + 0x60) <= range) {
        if (flags & 1) {
            u32 state = AT(u32, player, 0x90) & 0xFFFF0000;
            if (state == 0x01050000 || state == 0x01090000 || state == 0x010A0000) return 1;
        } else {
            if ((AT(u32, player, 0x90) & 0xFFFF0000) == 0x01060000) return 2;
        }
        return -1;
    }
    return 0;
}
