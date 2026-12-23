#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

extern u8 lbl_8026E940[];

void fn_800FE8C0(GameEntity *, s32, s32);
void fn_800FF638(GameEntity *, s32);

void fn_8010A2A8(GameEntity *e)
{
    u8 *pad;

    if (e->state92 <= 2) {
        return;
    }
    pad = lbl_8026E940;
    if (!(AT(u32, pad, 0x18) & 0x100)) {
        return;
    }
    if (AT(u32, lbl_803381B0, 0xA88) & 0x40000000) {
        return;
    }
    if (AT(u8, e, 0x7E7) == 0) {
        if ((AT(u32, pad, 0x14) & 0x0C040004) && (AT(u32, e, 0x2FC) & 0xFF000000) == 0x7F000000) {
            AT(f32, e, 0x2D4) = 0.0f;
            fn_800FE8C0(e, 1, 0xC);
            AT(u8, e, 0x830) = 0;
        } else {
            fn_800FF638(e, 0);
            AT(u8, e, 0x830) = 0;
        }
        return;
    }
    if (AT(u8, e, 0x10E4) == 0 && AT(u8, lbl_803381B0, 0x160) != 8) {
        return;
    }
    if ((AT(u32, e, 0x7E8) & 0x200) && AT(u8, lbl_803381B0, 0x160) != 7) {
        return;
    }
    fn_800FF638(e, 1);
    AT(u8, e, 0x830) = 0;
}
