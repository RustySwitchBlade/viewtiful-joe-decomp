#include "game.h"

typedef struct {
    u8 pad0[0x91];
    u8 state91;
} Part96F4C;

typedef struct {
    u8 pad0[0xA2];
    s16 valueA2;
    u8 padA4[0xA14 - 0xA4];
    u32 flagsA14;
    u8 padA18[0xB38 - 0xA18];
    u8 workB38[0x1060 - 0xB38];
    Part96F4C *parts[3];
} Owner96F4C;

s32 fn_800FE8C0(Owner96F4C *, s32, s32);
u16 fn_8009752C(Owner96F4C *);
void fn_8012A78C(void *);

s32 fn_80096F4C(Owner96F4C *e) {
    s16 i;
    s32 result;
    for (i = 0; i <= 2; i++) {
        if (e->parts[i]->state91 != 5) {
            break;
        }
    }
    if (i > 2) {
        e->flagsA14 |= 0x40000000;
        e->valueA2 = fn_8009752C(e);
        fn_8012A78C(e->workB38);
        e->flagsA14 &= ~0x00400000;
        e->flagsA14 &= ~0x08000000;
        if (e->valueA2 != -1) {
            fn_800FE8C0(e, 1, 2);
        } else {
            fn_800FE8C0(e, 1, 3);
        }
        result = 1;
    } else {
        result = 0;
    }
    return result;
}
