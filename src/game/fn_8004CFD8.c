#include "game.h"
#include "game_entity.h"

extern const f32 lbl_801FA1B4[];
extern const f32 lbl_801FA1B8[];
extern const f32 lbl_801FA1BC[];
extern const f32 lbl_801FA1C0[];
extern const f32 lbl_801FA1C4[];
extern const f64 lbl_801FA1C8;
extern const f32 lbl_801FA1D0[];
extern const f32 lbl_801FA1D4[];
extern const f32 lbl_801FA1D8[];

s32 fn_8004D6D4(GameEntity *, u32, s32, s32, s32);
f32 fn_800E9358(const GameVec3 *, const GameVec3 *, f32, f32);
void fn_800FE808(GameEntity *, f32, f32);
void fn_800FE8C0(GameEntity *, s32, s32);
int fn_800E36CC(GameEntity *);
f32 fn_8019D6A4(void);

void fn_8004CFD8(GameEntity *e) {
    GameEntity *player = &lbl_802C6280;
    register f32 dt asm("fr31");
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
                                                   e->transform.rotation.y, dt * lbl_801FA1B4[0]);
    e->transform.rotation.y = angle;
    distance = difference < 0 ? -difference : difference;
    if (angle >= lbl_801FA1B8[0]) {
        do {
            angle -= lbl_801FA1BC[0];
        } while (angle >= lbl_801FA1B8[0]);
        e->transform.rotation.y = angle;
    }
    __asm__ volatile("" ::: "memory");
    lower = e->transform.rotation.y;
    if (lower <= lbl_801FA1C0[0]) {
        do {
            wrapped = lower + lbl_801FA1BC[0];
            lower = wrapped;
        } while (wrapped <= lbl_801FA1C0[0]);
        e->transform.rotation.y = wrapped;
    }
    switch (e->state92) {
    case 0:
        fn_8004D6D4(e, 0x80000001, 0, 1, 6);
        randomValue = fn_8019D6A4();
        e->state92 = 1;
        (*(f32 *)((u8 *)e + 0xB0)) = randomValue * lbl_801FA1C4[0] + lbl_801FA1C4[0];
    case 1:
        remaining = (*(f32 *)((u8 *)e + 0xB0)) - dt;
        (*(f32 *)((u8 *)e + 0xB0)) = remaining;
        if ((f32)distance <= lbl_801FA1D0[0] || remaining < lbl_801FA1D4[0]) {
            fn_800FE8C0(e, 1, 0);
            return;
        }
        speed = dt * lbl_801FA1D8[0];
        fn_800FE808(e, speed, e->transform.rotation.y);
        fn_800E36CC(e);
        return;
    }
}
