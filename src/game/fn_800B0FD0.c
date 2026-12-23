#include "game.h"

typedef struct EffectGame { u8 pad0[0x10]; u8 *effects; u8 pad14[0x44 - 0x14]; u32 count; } EffectGame;

/* The loop is written as a guarded do-while: a for loop puts the offset's first
   assignment before the count test, where the original has it after. */
#define AT(type, b, o) (*(type *)((u8 *)(b) + (o)))
s32 fn_800C3358(void *, u16);
void fn_8019CAC0(void *);

void fn_800B0FD0(s32 mode)
{
    EffectGame *game = (EffectGame *)lbl_803381B0;
    u32 *bits = (u32 *)((u8 *)game + 0x4C2E0);
    s32 i;
    s32 offset;
    i = 0;
    if ((u32)i < game->count) {
        offset = 0;
        do {
            if ((bits[i >> 5] >> (i & 31)) & 1) {
                u8 *effect = game->effects + offset;
                if (fn_800C3358(effect, 0x2B8) != 0) {
                    if (mode == 0) {
                        AT(f32, effect, 0xC4) = 0.8799999952316284f;
                    } else if (AT(f32, effect, 0xC4) != 0.8799999952316284f) {
                        fn_8019CAC0(effect);
                    }
                }
            }
            game = (EffectGame *)lbl_803381B0;
            i++;
            offset += 0x388;
        } while ((u32)i < game->count);
    }
}
