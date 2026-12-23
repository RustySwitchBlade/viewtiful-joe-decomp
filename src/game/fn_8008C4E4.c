#include "game.h"

/* A collision object, as in fn_800A29A8. */
typedef struct {
    u8 pad0[0x28];
    GameEntity *owner; /* 0x28 */
    u8 pad2C[0x38 - 0x2C];
    u32 flags38;
} HitObj;

/* The entity's hit block at 0x5E8. */
typedef struct {
    u8 pad0[0xC0];
    HitObj *list[16];  /* 0xC0 */
    s16 count100;
    s16 count;         /* 0x102: entries in list */
} HitInfo;

f32 cosf(f32);
void fn_800A0C40(GameEntity *, const GameVec3 *, int, f32);
void fn_800FE8C0(GameEntity *, int, int);

/* With no hit: counts timerB0 down (while value7D1 is set) and, once it is at most 60, lowers value275
   and value276 to 60 and oscillates value78, value7C and scale80; requests state (3, 0) when it runs
   out. With a hit: picks the next state from the objects in the hit list. */
void fn_8008C4E4(GameEntity *e) {
    HitInfo *hits = (HitInfo *)((u8 *)e + 0x5E8);
    f32 step = lbl_803381B0->value52484;
    HitObj *hit;
    u32 i;

    if (e->kind90 == 3) {
        return;
    }
    if (hits->count == 0) {
        if (lbl_803381B0->flagsA80 & 0x800000) {
            return;
        }
        if (e->value7D1 != 0) {
            e->timerB0 -= step;
        }
        if (e->timerB0 < 0.0f) {
            fn_800FE8C0(e, 3, 0);
            return;
        }
        if (e->timerB0 <= 60.0f) {
            if (e->toggle7D2 != 0) {
                if (!(e->flags7A8 & 0x100)) {
                    GameVec3 v;

                    v.x = 0.0f;
                    v.y = 65.0f;
                    v.z = 0.0f;
                    e->flags7A8 |= 0x100;
                    e->timer7DC = 1000.0f;
                    fn_800A0C40(e, &v, 0, 1.8f);
                } else {
                    e->flags7A8 &= ~0x100;
                    e->timer7DC = 0.0f;
                }
            }
            if (e->value275 > 60) {
                e->value275 -= 6;
                if (e->value275 < 60) {
                    e->value275 = 60;
                }
            }
            if (e->value276 > 60) {
                e->value276 -= 6;
                if (e->value276 < 60) {
                    e->value276 = 60;
                }
            }
            e->timerAC += step * 0.6f;
            while (e->timerAC >= 3.1415927f) {
                e->timerAC -= 6.2831855f;
            }
            while (e->timerAC <= -3.1415927f) {
                e->timerAC += 6.2831855f;
            }
            e->value78 = e->value7C4 + cosf(e->timerAC) * 0.15f * step;
            e->value7C = e->value7C8 + cosf(e->timerAC) * 0.2f * step;
            e->scale80 = e->value7CC + cosf(e->timerAC) * 0.15f * step;
            if (lbl_803381B0->flagsAA4 & 0x40000000) {
                fn_800FE8C0(e, 3, 0);
            }
        }
    } else {
        for (i = 0; i < hits->count; i++) {
            GameEntity *other;

            hit = hits->list[i];
            other = hit->owner;
            if (other->state97 == 1) {
                return;
            }
            if (other->state97 == 3 && (other->state94 == 3 || other->state94 == 0xB4)) {
                fn_800FE8C0(e, 3, 1);
                return;
            }
        }
        hit = hits->list[0];
        e->valueFAC = 4000;
        if (lbl_803381B0->flagsAA4 & 0x40000000) {
            if (hit->flags38 & 0x10) {
                fn_800FE8C0(e, 2, 5);
            } else {
                fn_800FE8C0(e, 2, 4);
            }
        }
    }
}
