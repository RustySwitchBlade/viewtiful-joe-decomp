#include "game.h"
#include "game_entity.h"

void fn_800067D0(s8, u32, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, s32);
void fn_800F3A7C(GameEntity *entity);
void fn_800FE808(GameEntity *entity, f32 speed, f32 angle);
void fn_800FE8C0(GameEntity *entity, int a, int b);
struct HitRecord *fn_800FE970(GameEntity *target, GameEntity *entity, s32 bone, GameVec3 *offset,
                              f32 radius, u32 flags, s8 power);
void fn_8019D768(GameVec3, GameVec3 *);
extern GameEntity lbl_802C6280;

/* Moves the entity by timerB0 along its y rotation. While state2C0 is 0, valueA4 counts time, and while bit 0x40000000
   of flagsAA4 is set the three scales change: when state95 is 2 by 0.05 a call up to 4, else from time 4 on by 0.06 a
   call (value78) or 0.06 times the frame step (the other two) up to 5.
   With state95 at 2 it then calls fn_800F3A7C until time 120; otherwise it calls fn_800FE970 with three offsets as
   long as the screen x from fn_8019D768 is within a margin that grows with the scale. Past either limit it calls
   fn_800FE8C0. While state2C0 is set it does that too, except that a state95 of 1 clears state2C0. Every call then
   steps index9C through 0 to 3 and leaves only the matching one of the top four bits of flags17C set. */
void fn_800F3640(GameEntity *e)
{
    f32 step = lbl_803381B0->value52484;
    GameEntity *player = &lbl_802C6280;

    fn_800FE808(e, e->timerB0 * step, e->transform.rotation.y);
    if (e->state2C0 != 0) {
        if (e->state95 == 1) {
            e->state2C0 = 0;
        } else {
            fn_800FE8C0(e, 2, 0);
        }
    } else {
        u32 flags = 0x4000;

        if (e->state95 == 2) {
            flags = 1;
        }
        /* Matching aid: the same choice again. The value above is never read, but its branch ends the block after the
           compare, which keeps the load of 0x4000 behind it. */
        flags = e->state95 == 2 ? 1 : 0x4000;
        e->valueA4 += step;
        if (e->state95 == 2) {
            if (lbl_803381B0->flagsAA4 & 0x40000000) {
                e->value78 = e->value78 < 4.0f ? e->value78 + 0.05f : 4.0f;
                e->value7C = e->value7C < 4.0f ? e->value7C + 0.05f : 4.0f;
                e->scale80 = e->scale80 < 4.0f ? e->scale80 + 0.05f : 4.0f;
            }
        } else if ((lbl_803381B0->flagsAA4 & 0x40000000) && e->valueA4 >= 4.0f) {
            e->value78 += 0.06f;
            if (e->value78 > 5.0f) {
                e->value78 = 5.0f;
            }
            e->value7C += step * 0.06f;
            if (e->value7C > 5.0f) {
                e->value7C = 5.0f;
            }
            e->scale80 += step * 0.06f;
            if (e->scale80 > 5.0f) {
                e->scale80 = 5.0f;
            }
        }
        if (e->state95 != 2) {
            GameVec3 v;
            f32 max;
            f32 min;

            fn_800067D0(e->group794, e->flags8C & 0x80000, &e->transform.position, &e->transform.rotation, 0, &v, 0, 0);
            fn_8019D768(v, &v);
            max = e->scale80 * 30.0f + 512.0f;
            min = e->scale80 * -30.0f;
            if (max < v.x || min > v.x) {
                fn_800FE8C0(e, 2, 0);
            } else {
                v.x = 0.0f;
                v.y = 0.0f;
                v.z = -10.0f;
                fn_800FE970(player, e, 0, &v, e->scale80 * 15.0f, flags, e->scale80 * 10.0f);
                v.x = 35.0f;
                fn_800FE970(player, e, 0, &v, e->scale80 * 15.0f, flags, e->scale80 * 10.0f);
                v.x = -35.0f;
                fn_800FE970(player, e, 0, &v, e->scale80 * 15.0f, flags, e->scale80 * 10.0f);
            }
        } else if (e->valueA4 >= 120.0f) {
            fn_800FE8C0(e, 2, 0);
        } else {
            fn_800F3A7C(e);
        }
    }

    e->index9C = (e->index9C + 1) & 3;
    switch (e->index9C) {
    case 0:
        e->flags17C |= 0x80000000;
        e->flags17C &= ~0x40000000;
        e->flags17C &= ~0x20000000;
        e->flags17C &= ~0x10000000;
        break;
    case 1:
        e->flags17C &= ~0x80000000;
        e->flags17C |= 0x40000000;
        e->flags17C &= ~0x20000000;
        e->flags17C &= ~0x10000000;
        break;
    case 2:
        e->flags17C &= ~0x80000000;
        e->flags17C &= ~0x40000000;
        e->flags17C |= 0x20000000;
        e->flags17C &= ~0x10000000;
        break;
    case 3:
        e->flags17C &= ~0x80000000;
        e->flags17C &= ~0x40000000;
        e->flags17C &= ~0x20000000;
        e->flags17C |= 0x10000000;
        break;
    }
}
