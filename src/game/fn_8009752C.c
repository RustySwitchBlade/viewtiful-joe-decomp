#include "game.h"

typedef struct {
    u8 pad0[0xA2];
    s16 indexA2;
    u8 padA4[0x2B4 - 0xA4];
    s8 flags2B4[1];
} Obj97028;

typedef struct {
    u8 pad0[0x1060];
    Obj97028 *parts[3];
} Owner97028;

u16 fn_8009752C(Owner97028 *e) {
    s16 values[3];
    s16 i;
    s16 result;
    for (i = 0; i <= 2; i++) {
        values[i] = e->parts[i]->flags2B4[e->parts[i]->indexA2];
    }
    for (i = 1; i <= 2; i++) {
        if (values[0] != values[i]) {
            break;
        }
    }
    if (i > 2) {
        result = values[0];
    } else {
        result = -1;
    }
    return result;
}
