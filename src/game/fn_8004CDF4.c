#include "game.h"
#include "game_entity.h"

s32 fn_8004D6D4(GameEntity *, u32, s32, s32, s32);
f32 fn_800E9358(const GameVec3 *, const GameVec3 *, f32, f32);
void fn_800FE808(GameEntity *, f32, f32);
void fn_800FE8C0(GameEntity *, s32, s32);
int fn_800E36CC(GameEntity *);
f32 fn_8019D6A4(void);

void fn_8004CDF4(GameEntity *e) {
    GameEntity *player = &lbl_802C6280;
    f32 dt;
    f32 angle;
    f32 lower;
    f32 wrapped;
    f32 speed;
    f32 randomValue;
    f32 remaining;
    s32 difference = (s32)(e->transform.position.z - player->transform.position.z);
    s32 distance;

    dt = lbl_803381B0->value52484;
    angle = e->transform.rotation.y + fn_800E9358(&e->transform.position, &player->transform.position,
                                            e->transform.rotation.y, dt * 0.10471976f);
    e->transform.rotation.y = angle;
    distance = difference < 0 ? -difference : difference;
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
    switch (e->state92) {
    case 0:
        fn_8004D6D4(e, 0x80000001, 0, 1, 6);
        randomValue = fn_8019D6A4();
        e->state92++;
        (*(f32 *)((u8 *)e + 0xB0)) = randomValue * 30.0f + 40.0f;
    case 1:
        remaining = (*(f32 *)((u8 *)e + 0xB0)) - dt;
        (*(f32 *)((u8 *)e + 0xB0)) = remaining;
        if ((f32)distance <= 130.0f || remaining < 0.0f) {
            fn_800FE8C0(e, 1, 0);
            return;
        }
        speed = dt * 4.5f;
        fn_800FE808(e, speed, e->transform.rotation.y);
        fn_800E36CC(e);
        break;
    }
}

/* First constant of fn_8004CFD8's pool (its unit still reads it as an extern). */
const f32 lbl_801FA1B4 __attribute__((section(".rodata"))) = 0.10471976f;
