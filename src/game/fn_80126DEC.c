#include "game.h"

typedef struct Range {
    u8 pad[6];
    s16 min;
    s16 max;
    s16 stepA;
    s16 stepC;
} Range;

typedef struct Input {
    u8 pad[0x38];
    u32 flags38;
    u8 pad3C[8];
    u32 flags44;
} Input;

s16 fn_80126DEC(Input *in, Range *r, s16 value) {
    s16 step;

    if (in->flags38 & 0x20) {
        step = r->stepC;
    } else {
        step = r->stepA;
    }
    if (in->flags38 & 0x400) {
        if (in->flags38 & 1) {
            value = r->min;
        }
        if (in->flags38 & 2) {
            value = r->max;
        }
        if (in->flags38 & 8) {
            value = 0;
        }
        if (in->flags38 & 4) {
            value = 0;
        }
    } else {
        if (in->flags44 & 1) {
            value -= step;
        }
        if (in->flags44 & 2) {
            value += step;
        }
    }
    if (value < r->min) {
        value = r->max;
    }
    if (value > r->max) {
        value = r->min;
    }
    return value;
}
