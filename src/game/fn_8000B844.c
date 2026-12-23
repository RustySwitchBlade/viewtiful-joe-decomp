#include "game.h"

typedef struct { u32 kind, value4, value8, valueC; } TableEntry;
extern TableEntry lbl_802630C0[];

s32 fn_8000B844(u32 index, u32 *out0, u32 *out1, u32 *out2) {
    u32 kind = lbl_802630C0[index].kind;

    kind &= 0xFF;
    if ((kind & 0x80) == 0) {
        goto invalid;
    }
    {
        if (out0 != 0) *out0 = lbl_802630C0[index].value4;
        if (out1 != 0) *out1 = lbl_802630C0[index].value8;
        if (out2 != 0) *out2 = lbl_802630C0[index].valueC;
        return 1;
    }
invalid:
    if (kind & 0x40) return -1;
    return 0;
}
