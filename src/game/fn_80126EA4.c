#include "game.h"

typedef struct Range {
    f32 min;
    f32 max;
    f32 step;
    f32 fastStep;
    f32 *value[2];
} Range;

typedef struct Item {
    u8 pad0[3];
    s8 side;
    u8 pad4[0x2E - 4];
    s16 kind;
    u8 dirty[4];
    s8 index;
    u8 pad35[3];
    u32 flags;
    u8 pad3C[8];
    u32 input;
} Item;

extern Range lbl_8023BCF4[];
extern Range lbl_8023BD84[];
extern Range lbl_8023BF1C[];

/* Steps an item's selected value within its range table, wrapping at the ends, or jumps to
   the minimum, maximum or zero when the flags ask for it. Returns 1 if the value changed. */
s32 fn_80126EA4(Item *item)
{
    Range *range = NULL;
    f32 *slot;
    f32 step;
    f32 value;
    f32 old;
    s32 index;

    switch (item->kind) {
    case 1:
        range = &lbl_8023BCF4[item->index];
        break;
    case 2:
        range = &lbl_8023BD84[item->index];
        break;
    case 5:
        range = &lbl_8023BF1C[item->index];
        break;
    }
    if (item->side == 0) {
        slot = range->value[0];
    } else {
        slot = range->value[1];
    }
    if (item->flags & 0x20) {
        step = range->fastStep;
    } else {
        step = range->step;
    }
    value = *slot;
    old = value;
    if (item->flags & 0x400) {
        if (item->flags & 1) {
            value = range->min;
        }
        if (item->flags & 2) {
            value = range->max;
        }
        if (item->flags & 8) {
            value = 0.0f;
        }
        if (item->flags & 4) {
            value = 0.0f;
        }
    } else {
        if (item->input & 1) {
            value -= step;
        }
        if (item->input & 2) {
            value += step;
        }
    }
    if (value < range->min) {
        value = range->max;
    }
    if (value > range->max) {
        value = range->min;
    }
    /* Matching aid, not original spelling: emits nothing, but keeps the sign extension
       before the compare, which the compiler otherwise folds away. */
    __asm__("" : "=r"(index) : "0"(item->index));
    if ((s8)index == 1 && value == 0.0f) {
        value = 0.01f;
    }
    if (value == old) {
        return 0;
    }
    item->dirty[item->side] = 0;
    *slot = value;
    return 1;
}
