#include "game.h"

typedef struct OptionRange {
    s32 min;
    s32 max;
    s32 step;
    s32 fastStep;
    s32 *value[2];
} OptionRange;

typedef struct OptionItem {
    u8 pad0[3];
    s8 player;
    u8 pad4[0x2A];
    s16 menu;
    u8 changed[4];
    s8 option;
    u8 pad35[3];
    u32 flags;
    u8 pad3C[8];
    u32 input;
} OptionItem;

extern OptionRange lbl_8023BDFC[];
extern OptionRange lbl_8023BE44[];

s32 fn_8012702C(OptionItem *item)
{
    OptionRange *range;
    s32 *value;
    s32 step;
    s32 old;
    s32 v;
    s32 min;
    s32 max;

    if (item->menu == 3) {
        range = &lbl_8023BDFC[item->option];
    } else {
        range = &lbl_8023BE44[item->option];
    }
    if (item->player == 0) {
        value = range->value[0];
    } else {
        value = range->value[1];
    }
    if (item->flags & 0x20) {
        step = range->fastStep;
    } else {
        step = range->step;
    }
    old = *value;
    v = old;
    if (item->flags & 0x400) {
        min = range->min;
        if (item->flags & 1) {
            v = min;
        }
        max = range->max;
        if (item->flags & 2) {
            v = max;
        }
        if (item->flags & 8) {
            v = 0;
        }
        if (item->flags & 4) {
            v = 0;
        }
    } else {
        if (item->input & 1) {
            v -= step;
        }
        min = range->min;
        max = range->max;
        if (item->input & 2) {
            v += step;
        }
    }
    if (v < min) {
        v = max;
    }
    if (v > max) {
        v = min;
    }
    if (v == old) {
        return 0;
    }
    item->changed[item->player] = 0;
    *value = v;
    return 1;
}
