/* A state routine: toggles two bits of flags17C on a four-step counter, counts three timers down (each
   calls fn_800BCC98 a few times and restarts when it runs out), passes three changed copies of one
   damage record to fn_800DD9A0, and calls fn_800FE8C0 once valueA4 has counted up to 1800. */
#include "game.h"
#include "game_entity.h"

#define GAME lbl_803381B0

/* A damage record (fn_800DD9A0): 0x38 bytes, here with the floats that are changed below. */
typedef struct {
    u32 words0[2];
    f32 value8;
    f32 valueC;
    u32 words10[3];
    f32 value1C;
    f32 value20;
    f32 value24;
    u32 words28[4];
} DamageRecord;

extern const DamageRecord lbl_8021F0E8;

void fn_800BCC98(GameEntity *);
void fn_800DD9A0(GameEntity *, const void *);
void fn_800FE8C0(GameEntity *, s32, s32);

void fn_800BC304(GameEntity *e) {
    f32 step = GAME->value52484;
    DamageRecord rec;

    switch (e->state92) {
    case 0:
        e->state92++;
        e->valueA4 = 0.0f;
        e->state93 = 0;
        /* fallthrough */
    case 1:
        e->state93++;
        if (e->state93 > 3) {
            e->state93 = 0;
        } else if (e->state93 > 1) {
            e->flags17C |= 0x40000000;
            e->flags17C &= ~0x20000000;
        } else {
            e->flags17C &= ~0x40000000;
            e->flags17C |= 0x20000000;
        }
        if (GAME->flagsAA4 & 0x20000000) {
            e->value7C4 = 0.0f;
            e->value7C8 = 5.0f;
            e->value7CC = 3.0f;
        }
        e->value7C4 -= step;
        if (e->value7C4 <= 0.0f) {
            fn_800BCC98(e);
            fn_800BCC98(e);
            e->value7C4 = 12.0f;
        }
        if ((GAME->flagsAA4 & 0x40000000) && GAME->value52453 != 0) {
            e->value7C8 -= step;
            if (e->value7C8 <= 0.0f) {
                fn_800BCC98(e);
                fn_800BCC98(e);
                fn_800BCC98(e);
                fn_800BCC98(e);
                e->value7C8 = 6.0f;
            }
            e->value7CC -= step;
            if (e->value7CC <= 0.0f) {
                fn_800BCC98(e);
                fn_800BCC98(e);
                fn_800BCC98(e);
                e->value7CC = 18.0f;
            }
            rec = lbl_8021F0E8;
            if (e->flags174 & 0x80) {
                rec.value8 = 150.0f;
                rec.value1C *= 1.5f;
                rec.value20 *= 1.5f;
                rec.value24 *= 1.5f;
            } else {
                rec.value8 = 100.0f;
                rec.value1C *= 1.1f;
                rec.value20 *= 1.1f;
                rec.value24 *= 1.1f;
            }
            fn_800DD9A0(e, &rec);
            rec = lbl_8021F0E8;
            if (e->flags174 & 0x80) {
                rec.value8 = 100.0f;
                rec.valueC = 150.0f;
                rec.value1C *= 1.3f;
                rec.value20 *= 1.3f;
                rec.value24 *= 1.3f;
            } else {
                rec.value8 = 50.0f;
                rec.valueC = 100.0f;
            }
            fn_800DD9A0(e, &rec);
            rec = lbl_8021F0E8;
            if (e->flags174 & 0x80) {
                rec.value8 = 100.0f;
                rec.valueC = -150.0f;
                rec.value1C *= 1.3f;
                rec.value20 *= 1.3f;
                rec.value24 *= 1.3f;
            } else {
                rec.value8 = 50.0f;
                rec.valueC = -100.0f;
            }
            fn_800DD9A0(e, &rec);
        }
        e->valueA4 += step;
        if (e->valueA4 >= 1800.0f) {
            fn_800FE8C0(e, 3, 0);
        }
        break;
    }
}
