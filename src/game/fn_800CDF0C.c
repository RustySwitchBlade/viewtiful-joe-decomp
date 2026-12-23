#include "game.h"

/* Per-effect work at Effect+0x114. */
typedef struct EffectWork {
    u8 pad0[0x24];
    f32 limit24;        /* 0x24 */
    f32 step28;         /* 0x28 */
    GameVec3 saved2C;   /* 0x2C */
    GameVec3 position38; /* 0x38 */
    f32 time44;         /* 0x44 */
} EffectWork;

typedef struct Effect {
    u8 pad0[0x40];
    GameVec3 position; /* 0x40 */
    u8 pad4C[0x74 - 0x4C];
    GameVec3 rotation; /* 0x74 */
    GameVec3 value80;  /* 0x80 */
    u8 pad8C[0x98 - 0x8C];
    f32 value98;
    u8 pad9C[0xA5 - 0x9C];
    u8 stateA5;
    u8 stepA6;
    u8 padA7[0xCA - 0xA7];
    u8 valueCA;
    u8 padCB[0x114 - 0xCB];
    EffectWork work; /* 0x114 */
} Effect;

/* The part of lbl_803381B0 used here. */
typedef struct EffectGame {
    u8 pad0[0x524B4];
    GameVec3 value524B4;
} EffectGame;

void *memset();
s32 fn_80005378(s32, s32, f32);
s32 fn_80129D10(s32, s32);

/*
 * State 0 of lbl_8022118C. Step 0 lowers value98 to 1 and waits for rotation.z to pass its limit, step 1 adds the
 * game's offset at 0x524B4 to the saved position until time44 runs out, and step 2 restores it and selects state 1.
 */
void fn_800CDF0C(Effect *e)
{
    EffectWork *work = &e->work;
    GameVec3 zero;

    memset(&zero, 0, sizeof(zero));
    switch (e->stepA6) {
    case 0:
        e->value98 -= work->step28;
        if (e->value98 < 1.0f) {
            e->value98 = 1.0f;
        }
        if (e->rotation.z > work->limit24) {
            e->rotation.z = work->limit24;
            work->saved2C = e->value80;
            e->value80 = zero;
            if (e->valueCA != 0) {
                fn_80005378(2, 10, 50.0f);
                fn_80129D10(0, 0xAD);
            }
            work->position38 = e->position;
            work->time44 = 10.0f;
            e->stepA6++;
        }
        break;
    case 1:
        e->position.x = work->position38.x + ((EffectGame *)lbl_803381B0)->value524B4.x;
        e->position.y = work->position38.y + ((EffectGame *)lbl_803381B0)->value524B4.y;
        work->time44 -= 1.0f;
        if (work->time44 < 0.0f) {
            e->stepA6++;
        }
        break;
    case 2:
        e->position.x = work->position38.x;
        e->position.y = work->position38.y;
        e->position.z = work->position38.z;
        e->stateA5 = 1;
        break;
    }
}
