#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_800E3A28(u8 *anim, void *model);
void fn_800E4050(GameEntity *);
void fn_800E3F34(u8 *anim, void *position);
s32 fn_800E37E8(u8 *anim);

s32 fn_800E36CC(GameEntity *e)
{
    u8 *anim = (u8 *)e + 0xCC;
    s32 result;

    if (AT(void *, anim, 0x0) == 0) {
        return 0;
    }
    if (!(AT(u32, lbl_803381B0, 0xA70) & 0x8000000)) {
        AT(f32, anim, 0x38) = 1.0f;
    }
    fn_800E3A28(anim, AT(void *, e, 0x84));
    if (AT(u16, anim, 0xC) & 0x10) {
        fn_800E4050(e);
    } else if (AT(u16, anim, 0xC) & 8) {
        fn_800E3F34(anim, AT(u8 *, e, 0x84) + 0x60);
    } else if (AT(u16, anim, 0xC) & 0x1000) {
        AT(f32, e, 0x60) = 0.0f;
        AT(f32, e, 0x64) = 0.0f;
        AT(f32, e, 0x68) = 0.0f;
        fn_800E3F34(anim, (u8 *)e + 0x60);
    }
    AT(u16, anim, 0x3E)++;
    e->flags174 &= ~0x10000;
    result = 0;
    if (!(AT(u16, anim, 0xC) & 0x80)) {
        result = fn_800E37E8(anim);
        if (result) {
            e->flags174 |= 0x10000;
        }
        if (result == 1) {
            e->flags174 &= ~0x20000;
        }
    }
    return result;
}
