#include "game.h"

typedef struct Effect {
    u8 pad0[0x222];
    s16 value222;
    u8 pad224[0x24F - 0x224];
    u8 kind24F;
    u8 pad250[0x388 - 0x250];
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

void OSReport(const char *, ...);
void fn_8019D4E0(Effect *effect, s16 index, s32 kind);

/* Sets up the first unused effect (fn_8019D4E0) and returns it. If all are used, kind 1 gets none and any other kind
   replaces the first effect of kind 1. Returns NULL if there is none. */
Effect *fn_8019C998(s32 kind)
{
    s32 i;
    u32 *bits = GAME->usedBits;
    Effect *effect;

    for (i = 0; i < GAME->count; i++) {
        if (!((bits[i >> 5] >> (i & 31)) & 1)) {
            effect = &GAME->effects[i];
            fn_8019D4E0(effect, i, kind);
            return effect;
        }
    }
    if (kind == 1) {
        OSReport("NO PULL ESP ESP PRI TYPE LOW\n");
        return NULL;
    }
    for (i = 0; i < GAME->count; i++) {
        if ((bits[i >> 5] >> (i & 31)) & 1) {
            effect = &GAME->effects[i];
            if (effect->kind24F == 1) {
                fn_8019D4E0(effect, i, kind);
                return effect;
            }
        }
    }
    OSReport("NO PULL ESP\n");
    return NULL;
}
