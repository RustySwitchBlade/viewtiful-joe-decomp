#include "game.h"

typedef struct {
    u8 pad0[0x91];
    u8 state91;
    u8 pad92[0xA0 - 0x92];
    s16 valueA0;
} Part96E88;

typedef struct {
    u8 pad0[0xA14];
    u32 flagsA14;
    u8 padA18[0x1060 - 0xA18];
    Part96E88 *parts[3];
} Owner96E88;

s32 fn_800FE8C0(Part96E88 *, s32, s32);

void fn_80096E88(Owner96E88 *e, s32 value) {
    s16 i;
    Part96E88 *p;
    for (i = 0; i <= 2; i++) {
        p = e->parts[i];
        if (p->state91 == 1) {
            break;
        }
    }
    if (i > 2) {
        return;
    }
    p = e->parts[i];
    if (value != -1) {
        p->valueA0 = value;
        fn_800FE8C0(p, 1, 3);
    } else {
        p->valueA0 = value;
        fn_800FE8C0(p, 1, 2);
    }
    if (lbl_803381B0->flagsAA4 & 0x40000000) {
        e->flagsA14 |= 0x20000000;
    }
}
