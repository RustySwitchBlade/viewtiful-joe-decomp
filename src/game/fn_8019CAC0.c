#include "game.h"

typedef struct Effect {
    u8 pad0[0x222];
    s16 value222;
    u8 pad224[0x388 - 0x224];
} Effect;

typedef struct EffectGame {
    u8 pad0[0x10];
    Effect *effects;
    u8 pad14[0x44 - 0x14];
    u32 count;
    u8 pad48[0x4C2E0 - 0x48];
    u32 usedBits[1]; /* 0x4C2E0: a bit per entry of effects; the length is not known */
} EffectGame;

#define GAME ((EffectGame *)lbl_803381B0)

/* Marks an effect as unused: clears its value222 and its bit in usedBits. */
void fn_8019CAC0(Effect *effect)
{
    u32 *bits = GAME->usedBits;
    Effect *entry;
    u32 i;

    if (effect == NULL) return;
    entry = GAME->effects;
    for (i = 0; i < GAME->count; i++, entry++) {
        if (entry == effect) {
            entry->value222 = 0;
            bits[i >> 5] &= ~(1 << (i & 31));
            return;
        }
    }
}
