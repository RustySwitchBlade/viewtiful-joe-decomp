#include "game.h"

typedef struct Work {
    u8 kind0;
    u8 pad1[3];
    u32 flags4;
    f32 height8;
} Work;

typedef struct Effect {
    u8 pad0[0x44];
    f32 y44;
    u8 pad48[0xA4 - 0x48];
    u8 stateA4;
    u8 padA5[3];
    f32 color[4];
    u8 padB8[0xC9 - 0xB8];
    s8 valueC9;
    u8 padCA[0xD0 - 0xCA];
    u32 flagsD0;
    u8 padD4[0x114 - 0xD4];
    Work work114;
    u8 pad120[0x228 - 0x120];
    f32 time228;
} Effect;

typedef struct EffectGame {
    u8 pad0[0xA70];
    u32 flagsA70;
    u8 padA74[0x52424 - 0xA74];
    f32 value52424;
    u8 pad52428[0x52478 - 0x52428];
    f32 value52478;
} EffectGame;

#define GAME ((EffectGame *)lbl_803381B0)

extern void (*lbl_80221014[])(Effect *);

void fn_800C42C4(Effect *e);
void fn_8019CAC0(Effect *e);

/*
 * Passes the effect to fn_8019CAC0 when flag 1 is set. Otherwise calls the handler for stateA4 and counts time228 down,
 * then does the same once the time is up (kinds 1 and 3 set valueC9 instead), y44 has reached height8, or color[3] or
 * all of color[0..2] are below 1.
 */
void fn_800C5758(Effect *e)
{
    s32 done = 0;
    Work *work = &e->work114;

    if (e->flagsD0 & 1) {
        fn_8019CAC0(e);
        return;
    }
    lbl_80221014[e->stateA4](e);
    fn_800C42C4(e);
    if (e->time228 >= 1.1920929e-07f) {
        if (e->work114.kind0 == 2) {
            e->time228 -= 1.0f;
            if (e->time228 <= 1.1920929e-07f) {
                done = 1;
            }
        } else if (e->work114.kind0 == 1 || e->work114.kind0 == 3) {
            e->time228 -= 1.0f;
            if (e->time228 <= 1.1920929e-07f) {
                e->valueC9 = 1;
            }
        } else {
            e->time228 -= GAME->value52478;
            if (e->time228 <= 1.1920929e-07f) {
                done = 1;
            }
        }
    }
    if (work->flags4 & 2) {
        work->height8 = GAME->value52424;
    }
    if ((work->flags4 & 1) && e->y44 >= work->height8) {
        done = 1;
    }
    if (work->kind0 == 3) {
        if (GAME->flagsA70 & 0x8000000) {
            e->flagsD0 |= 0x1000;
        } else {
            e->flagsD0 &= ~0x1000;
        }
    }
    if (e->color[3] < 1.0f || (e->color[0] < 1.0f && e->color[1] < 1.0f && e->color[2] < 1.0f)) {
        done = 1;
    }
    if (done) {
        fn_8019CAC0(e);
    }
}
