#include "game.h"

typedef struct Range {
    void *value;
    s8 type;
    u8 pad5;
    s16 min;
    s16 max;
    s16 stepA;
    s16 stepC;
} Range;

typedef struct Input {
    u8 pad[0x28];
    u8 value28;
    u8 pad29[0xF];
    u32 flags38;
    u8 pad3C[8];
    u32 flags44;
} Input;

s16 fn_80126DEC(Input *in, Range *r, s16 value);

/* Steps the byte or halfword a Range points at; type 8 is a byte with a maximum of 3. */
void fn_80126BCC(Input *in, Range *r) {
    if (r->type == 0) {
        *(s8 *)r->value = fn_80126DEC(in, r, *(s8 *)r->value);
    } else if (r->type == 1) {
        *(s16 *)r->value = fn_80126DEC(in, r, *(s16 *)r->value);
    } else if (r->type == 8) {
        r->max = 3;
        *(s8 *)r->value = fn_80126DEC(in, r, *(s8 *)r->value);
    }
}

/* Steps one byte of a halfword: the low one when value28 is 1, else the high one. */
void fn_80126C5C(Input *in, Range *r) {
    s16 value = *(s16 *)r->value;
    s16 part;

    if (in->value28 != 1) {
        part = value >> 8;
        value &= 0xFF;
    } else {
        part = value & 0xFF;
        value &= 0xFF00;
    }
    part = fn_80126DEC(in, r, part);
    if (in->value28 != 1) {
        value |= part << 8;
    } else {
        value |= part & 0xFF;
    }
    *(s16 *)r->value = value;
}

/* Steps one part of a halfword: the top four bits when value28 is 14, else the low twelve. */
void fn_80126CEC(Input *in, Range *r) {
    u16 value = *(u16 *)r->value;
    u16 part;

    if (in->value28 == 14) {
        part = value >> 12;
        value &= 0xFFF;
    } else {
        part = value & 0xFFF;
        value &= 0xF000;
    }
    part = fn_80126DEC(in, r, part);
    if (in->value28 == 14) {
        value = (part << 12) | value;
    } else {
        value = value | (part & 0xFFF);
    }
    *(u16 *)r->value = value;
}
