#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct PadState {
    u8 pad0[0x14];
    u32 held;
    u32 pressed;
} PadState;

extern PadState lbl_8026E940;
s32 fn_800FFF8C(GameEntity *hero);
s32 fn_80100D68(GameEntity *hero);
s32 fn_80105D04(GameEntity *hero);
s32 fn_8010AF28(GameEntity *hero);
void fn_800FF638(GameEntity *hero, s32 mode);

void fn_80104C00(GameEntity *hero)
{
    f32 step = lbl_803381B0->value52484 * AT(f32, hero, 0x1100);
    PadState *pad;

    if (lbl_8026E940.held & 0x10001) {
        AT(f32, hero, 0x2EC) = 3.1415927f;
    } else if (lbl_8026E940.held & 0x20002) {
        AT(f32, hero, 0x2EC) = 0.0f;
    }
    pad = &lbl_8026E940;
    if (pad->held & 0x30003) {
        AT(f32, hero, 0x7F0) += step * 0.42f;
    }
    if (AT(f32, hero, 0x7F0) > 4.5f) {
        AT(f32, hero, 0x7F0) = 4.5f;
    }
    if (fn_800FFF8C(hero) != 0 || fn_80100D68(hero) != 0 || fn_80105D04(hero) != 0 || fn_8010AF28(hero) != 0) {
        return;
    }
    if (!(pad->pressed & 0x100) || (AT(u32, lbl_803381B0, 0xA88) & 0x40000000)) {
        return;
    }
    if (AT(u8, hero, 0x7E7) == 0) {
        fn_800FF638(hero, 0);
        return;
    }
    if ((AT(u8, hero, 0x10E4) != 0 || AT(u8, lbl_803381B0, 0x160) == 8) &&
        (!(AT(u32, hero, 0x7E8) & 0x200) || AT(u8, lbl_803381B0, 0x160) == 7)) {
        fn_800FF638(hero, 1);
    }
}
