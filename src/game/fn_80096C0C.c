#include "game.h"
#include "game_entity.h"

typedef struct {
    u8 pad0[0xAC];
    f32 timerAC;
    f32 timerB0;
    u8 padB4[0x2B4 - 0xB4];
    u8 bytes2B4[6];
} Part96CD8;

typedef struct {
    u8 pad0[0x92];
    u8 state92;
    u8 pad93[0x9C - 0x93];
    s16 index9C;
    u8 pad9E[0xA4 - 0x9E];
    f32 valueA4;
    u8 padA8[0xA14 - 0xA8];
    u32 flagsA14;
    u8 padA18[0xB38 - 0xA18];
    s32 soundB38;
    u8 padB3C[0x1060 - 0xB3C];
    Part96CD8 *parts[3];
} Owner96CD8;

void fn_800FE8C0(void *, s32, s32);
s32 fn_80129E1C(void *, s32, s32);
void fn_8012A688(void *, s32, void *, s32, s32);

void fn_80096C0C(GameEntity *e) {
    switch (e->state92) {
    case 0:
        if (e->flagsA14 & 0x01000000) {
            if (++e->mode9B4 > 2) {
                e->mode9B4 = 2;
            }
        }
        e->valueA4 = 0.0f;
        e->state92++;
        break;
    case 1:
        if (e->valueA4++ > 60.0f) {
            if (!(e->flagsA14 & 0x10000000)) {
                fn_800FE8C0(e, 1, 4);
            } else {
                fn_800FE8C0(e, 1, 0);
            }
        }
        break;
    }
}

void fn_80096CD8(Owner96CD8 *e) {
    s16 i;
    s32 done;

    switch (e->state92) {
    case 0:
        {
            /* Matching aid: the entry jump into the loop test reproduces the
               original layout; not evidence of the original spelling. */
            u8 *b = e->parts[0]->bytes2B4;
            i = 0;
            goto test;
            do {
                i++;
                if (i > 5) {
                    break;
                }
            test:;
            } while (b[i] == 0);
        }
        if (i > 5) {
            e->flagsA14 |= 0x00800000;
            fn_800FE8C0(e, 1, 0);
        } else {
            fn_80129E1C(e, 1, 0);
            e->index9C = 0;
            e->valueA4 = 0.0f;
            e->state92++;
        }
        break;
    case 1:
        if (e->index9C <= 2) {
            if (e->valueA4++ > 1.0f) {
                fn_800FE8C0(e->parts[e->index9C], 1, 1);
                e->valueA4 = 0.0f;
                e->index9C++;
            }
        }
        if (e->index9C > 2) {
            done = 1;
            for (i = 0; i <= 2; i++) {
                Part96CD8 *p = e->parts[i];
                if (p->timerB0 < p->timerAC * 19.0f) {
                    done = 0;
                }
            }
            if (done) {
                e->flagsA14 &= ~0x60000000;
                fn_800FE8C0(e, 1, 1);
                fn_8012A688(&e->soundB38, 2, e, 0, 0);
            }
        }
        break;
    }
}
