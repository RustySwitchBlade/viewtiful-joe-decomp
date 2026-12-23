#include "game.h"
#include "game_entity.h"

void fn_800FE8C0(GameEntity *, s32, s32);
f32 sinf(f32);

typedef struct {
    u8 pad0[0x70];
    f32 rotY;
    u8 pad74[0x8C - 0x74];
    u32 flags8C;
    u8 pad90[0x95 - 0x90];
    u8 state95;
    u8 pad96[0x9C - 0x96];
    s16 count9C;
    s16 done9E;
    u8 padA0[0xA2 - 0xA0];
    s16 timerA2;
    u8 padA4[0xB0 - 0xA4];
    f32 timerB0;
    u8 padB4[0x2D4 - 0xB4];
    f32 referenceY;
    u8 pad2D8[0x796 - 0x2D8];
    u8 value796;
    u8 pad797[0x7A8 - 0x797];
    u32 flags7A8;
    f32 phase7AC;
    u8 pad7B0[0x830 - 0x7B0];
    u8 state830;
} Obj;

void fn_80075994(Obj *e) {
    f32 step = lbl_803381B0->value52484;

    e->value796 = 0;
    e->state830 = 0;
    e->flags7A8 &= ~0x10;
    if (e->timerA2 == 0) {
        e->phase7AC += 0.04f;
        e->rotY = sinf(e->phase7AC) * 0.5f * step;
        while (e->rotY >= 3.1415927f) e->rotY -= 6.2831855f;
        while (e->rotY <= -3.1415927f) e->rotY += 6.2831855f;
        if (e->done9E == 0) {
            if (e->count9C > 1) {
                e->done9E = 1;
                e->flags8C &= ~0x2000;
            }
            e->count9C++;
        }
        e->referenceY = -32000.0f;
    }
    if (e->state95 == 1) {
        e->timerB0 += step;
        if (e->timerB0 >= 600.0f) {
            fn_800FE8C0((GameEntity *)e, 3, 0);
        }
    }
}
