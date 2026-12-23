#include "game.h"
#include "game_entity.h"

f32 fn_80032E28(GameEntity *);
s32 fn_8004E170(GameEntity *);
s32 fn_8004E178(GameEntity *);
void fn_800518BC(GameEntity *, f32);
void fn_800A1B68(GameEntity *);
void fn_800DD9A0(GameEntity *, void *);
int fn_800E348C(GameEntity *, int, int, int, int);
int fn_800E36CC(GameEntity *);
f32 fn_800E93E8(f32, f32, f32);
extern u8 lbl_80217384[];

void fn_8004EBD4(GameEntity *e) {
    f32 dt = lbl_803381B0->value52484;
    f32 target;
    f32 step;
    f32 turn;
    f32 angle;
    f32 lower;
    f32 wrapped;

    fn_800518BC(e, 0.0f);
    *(u8 *)((u8 *)e + 0x830) = 0;
    e->flags7A8 &= ~0x10;
    switch (e->state92) {
    case 0:
        fn_800DD9A0(e, lbl_80217384);
        fn_800A1B68(e);
        e->flags7A8 &= ~0x100;
        if (fn_8004E170(e) != 0)
            break;
    case 1:
        {
            f32 t = fn_80032E28(e);
            step = 0.10471976f;
            *(f32 *)((u8 *)e + 0x2EC) = t;
            turn = fn_800E93E8(e->transform.rotation.y, t, dt * step);
        }
        if ((turn < 0.0f ? -turn : turn) < step) {
            fn_800E348C(e, 0, 0, 1, 4);
            e->state92 = 3;
        } else {
            fn_800E348C(e, 1, 0, 5, 2);
            e->state92 = 2;
        }
        e->valueA4 = 0.0f;
        break;
    case 2:
        fn_800E36CC(e);
        target = fn_80032E28(e);
        step = dt * 0.10471976f;
        *(f32 *)((u8 *)e + 0x2EC) = target;
        turn = fn_800E93E8(e->transform.rotation.y, target, step);
        if ((turn < 0.0f ? -turn : turn) < step) {
            fn_800E348C(e, 0, 0, 1, 4);
            e->state92 = 3;
        } else {
            angle = e->transform.rotation.y + turn;
            e->transform.rotation.y = angle;
            if (angle >= 3.1415927f) {
                do {
                    angle -= 6.2831855f;
                } while (angle >= 3.1415927f);
                e->transform.rotation.y = angle;
            }
            lower = e->transform.rotation.y;
            if (lower <= -3.1415927f) {
                do {
                    wrapped = lower + 6.2831855f;
                    lower = wrapped;
                } while (wrapped <= -3.1415927f);
                e->transform.rotation.y = wrapped;
            }
        }
        e->valueA4 += dt;
        if (e->valueA4 >= 24.0f) {
            e->valueA4 = 0.0f;
            fn_8004E178(e);
        }
        break;
    case 3:
        fn_800E36CC(e);
        e->valueA4 += dt;
        if (e->valueA4 >= 24.0f) {
            e->valueA4 = 0.0f;
            fn_8004E178(e);
        }
        break;
    }
}
