#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct Blink { u8 *frames; s16 count; u8 pad6[2]; } Blink;

extern Blink lbl_802495B4[];
void fn_8018996C(void *, s32);
f32 fn_8019D6A4();

void fn_80189A10(u8 *anim)
{
    f32 step = AT(f32, lbl_803381B0, 0x52484);
    Blink *blink = &lbl_802495B4[anim[0]];
    GameEntity *player = &lbl_802C6280;
    AT(f32, anim, 0x4) -= step;
    if (AT(f32, anim, 0x4) < 0.0f) {
        AT(s16, anim, 0x2)++;
        if (AT(s16, anim, 0x2) >= blink->count) AT(s16, anim, 0x2) = 0;
        fn_8018996C(player, blink->frames[AT(s16, anim, 0x2) * 2 + 1]);
        AT(f32, anim, 0x4) = fn_8019D6A4() * AT(f32, anim, 0x8) + AT(f32, anim, 0x8) * 0.5f;
    }
}
