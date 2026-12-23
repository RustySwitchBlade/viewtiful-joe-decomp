#include "game.h"
#include "game_entity.h"

f32 fn_80032E28(GameEntity *);
void fn_800A1924(GameEntity *, const GameVec3 *, const GameVec3 *, int, int);
void fn_800A1B68(GameEntity *);
int fn_800A42C4(GameEntity *, u32, int, u32, int);
void fn_800B33B8(GameEntity *);
int fn_800E36CC(GameEntity *);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
void fn_800FE8C0(GameEntity *, int, int);
int fn_80129E1C(GameEntity *, int, int);
u32 fn_8019D630(void);

/* Runs the entity's four states while valueA4 counts down. 0 picks the next one by state91: 1 for 0x1E,
   2 for 0x19, else 3. 1 turns the entity towards the angle fn_80032E28 returns and moves on to 2 when a
   bit of flags174 is set. 1, 2 and 3 call fn_800FE8C0 once valueA4 is below zero. */
void fn_800AEFD0(GameEntity *e) {
    f32 step = lbl_803381B0->value52484;

    e->valueA4 -= step;
    switch (e->state92) {
    case 0:
        if (e->state91 == 0x1E) {
            fn_800A42C4(e, 0x8000000D, 0, 0, 3);
            fn_80129E1C(e, (fn_8019D630() & 3) + 0x19, 0);
            e->valueA4 = 120.0f;
            e->state92++;
        } else if (e->state91 == 0x19) {
            if (e->transform.position.y < e->referenceY) {
                fn_800A42C4(e, 0, 0, 0x80000001, 8);
            } else {
                fn_800A42C4(e, 0x80000000, 0, 0x80000001, 8);
            }
            e->valueA4 = 120.0f;
            e->state92 = 2;
        } else {
            GameVec3 a;
            GameVec3 b;

            a.x = 0.0f;
            a.y = 0.0f;
            a.z = 0.0f;
            b.x = 50.0f;
            b.y = 0.0f;
            b.z = 60.0f;
            e->timer7DC = 3.0f;
            fn_800A1924(e, &a, &b, 4, 1);
            fn_800A42C4(e, 0x80000020, 0, 0x80000001, 8);
            e->valueA4 = 240.0f;
            e->state92 = 3;
            break;
        }
        fn_800B33B8(e);
    case 1:
        e->angle2EC = fn_80032E28(e);
        e->transform.rotation.y += fn_800E93E8(e->transform.rotation.y, e->angle2EC, step * 0.10471976f);
        while (e->transform.rotation.y >= 3.1415927f) {
            e->transform.rotation.y -= 6.2831855f;
        }
        while (e->transform.rotation.y <= -3.1415927f) {
            e->transform.rotation.y += 6.2831855f;
        }
        if (e->flags174 & 0x10000) {
            fn_800A42C4(e, 0x80000000, 0, 0x80000001, 2);
            e->state92++;
        }
    case 2:
        fn_800E36CC(e);
        if (e->valueA4 < 0.0f) {
            fn_800FE8C0(e, 1, 1);
        }
        break;
    case 3:
        fn_800E36CC(e);
        if (e->valueA4 < 0.0f) {
            e->timer7DC = 0.0f;
            fn_800A1B68(e);
            fn_800FE8C0(e, 1, 0xF);
        }
        break;
    }
}
