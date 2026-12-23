#include "game.h"

/* One of three small counters. fn_801A9398 copies each `value` to `previous`; when they differ, `direction` and `timer`
   are set here. */
typedef struct Level {
    s8 value;
    s8 previous;
    s16 direction;
    s16 timer;
} Level;

/* Partial: the object lbl_80338248 points at, inside the game object. */
typedef struct State {
    u8 pad0[0xCE];
    u8 valueCE;
    u8 padCF;
    Level levels[3]; /* 0xD0 */
} State;

/* The screen-effect flag words, one bit per effect: as the game sets them, as latched here for this frame, and as
   they were latched before that. */
typedef struct EffectFlags { u8 pad0[0xA98]; u32 requested; u32 current; u32 previous; } EffectFlags;
#define EFFECTS ((EffectFlags *)lbl_803381B0)

extern State *lbl_80338248;

/* Clamps the three levels to 0..4, starts or counts down their timers, and steps the screen-effect bits. While one of
   the effects in the mask is on and a level at 0 still has its timer running, the bits that are on stay as they are. */
void fn_801A8EF0(void)
{
    lbl_80338248 = (State *)((u8 *)lbl_803381B0 + 0xDF20);
    if (lbl_80338248->levels[0].value > 4) lbl_80338248->levels[0].value = 4;
    if (lbl_80338248->levels[0].value < 0) lbl_80338248->levels[0].value = 0;
    if (lbl_80338248->levels[1].value > 4) lbl_80338248->levels[1].value = 4;
    if (lbl_80338248->levels[1].value < 0) lbl_80338248->levels[1].value = 0;
    if (lbl_80338248->levels[2].value > 4) lbl_80338248->levels[2].value = 4;
    if (lbl_80338248->levels[2].value < 0) lbl_80338248->levels[2].value = 0;

    if (lbl_80338248->levels[0].timer > 0) lbl_80338248->levels[0].timer--;
    if (lbl_80338248->levels[0].value != lbl_80338248->levels[0].previous) {
        lbl_80338248->levels[0].timer = 16;
        if (lbl_80338248->levels[0].value > lbl_80338248->levels[0].previous) lbl_80338248->levels[0].direction = 1;
        else lbl_80338248->levels[0].direction = -1;
    }
    if (lbl_80338248->levels[1].timer > 0) lbl_80338248->levels[1].timer--;
    if (lbl_80338248->levels[1].value != lbl_80338248->levels[1].previous) {
        lbl_80338248->levels[1].timer = 16;
        if (lbl_80338248->levels[1].value > lbl_80338248->levels[1].previous) lbl_80338248->levels[1].direction = 1;
        else lbl_80338248->levels[1].direction = -1;
    }
    if (lbl_80338248->levels[2].timer > 0) lbl_80338248->levels[2].timer--;
    if (lbl_80338248->levels[2].value != lbl_80338248->levels[2].previous) {
        lbl_80338248->levels[2].timer = 16;
        if (lbl_80338248->levels[2].value > lbl_80338248->levels[2].previous) lbl_80338248->levels[2].direction = 1;
        else lbl_80338248->levels[2].direction = -1;
    }

    EFFECTS->previous = EFFECTS->current;
    if (!(EFFECTS->current & 0x03C20800) ||
        ((lbl_80338248->levels[0].value != 0 || lbl_80338248->levels[0].timer <= 0) &&
         (lbl_80338248->levels[1].value != 0 || lbl_80338248->levels[1].timer <= 0) &&
         (lbl_80338248->levels[2].value != 0 || lbl_80338248->levels[2].timer <= 0))) {
        EFFECTS->current = EFFECTS->requested;
    }
    lbl_80338248->valueCE = 0;
}
