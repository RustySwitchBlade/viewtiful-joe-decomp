#include "game.h"

void fn_80061614(GameEntity *);
int fn_800E348C(GameEntity *, int, int, int, int);
void fn_800067D0(s8 group, u32 flag, const GameVec3 *position, const GameVec3 *rotation, const GameVec3 *a,
                 GameVec3 *b, GameVec3 *c, s32 d);
void fn_8019D768(GameVec3, GameVec3 *);
void fn_80061674(GameEntity *);
void fn_800FE8C0(GameEntity *, s32, s32);
int fn_800E36CC(GameEntity *);
void fn_800FE808(GameEntity *, f32, f32);

/* State handler on state92: 0 turns toward target820 and records position.y in angle7B0; 1 raises position.y from
 * there by target7B8.y, which grows to a limit, and goes to 2 once state2C0 or a flag is set or the projected x is
 * below dt * 20 or above 512 - dt * 20; 2 calls fn_800FE8C0. */
void fn_8006129C(GameEntity *e) {
    f32 dt = lbl_803381B0->value52484;
    GameVec3 screen;

    e->value7EC = dt * 1.8f;
    switch (e->state92) {
    case 0:
        if (e->flags7A8 & 0x200) {
            fn_80061614(e);
        }
        fn_800E348C(e, 1, 0, 5, 6);
        e->flags8C &= ~0x8000;
        e->flags7A8 |= 0x10;
        e->state830 = 0;
        if (e->target820.z > e->transform.position.z) {
            e->transform.rotation.y = 0.0f;
        } else {
            e->transform.rotation.y = 3.1415927f;
        }
        e->target7B8.y = 0.0f;
        e->angle7B0 = e->transform.position.y;
        e->state2C0 = 0;
        e->state92++;
    case 1:
        e->transform.position.y = e->angle7B0 + e->target7B8.y;
        e->target7B8.y += dt * 4.0f;
        if (e->target7B8.y > 60.000004f) {
            e->target7B8.y = 60.000004f;
        }
        e->speed7F0 = -16.8f;
        fn_800FE808(e, dt * -16.8f, e->transform.rotation.y);
        if (e->state2C0 != 0 || (e->flags174 & 0x20)) {
            e->state92++;
        } else {
            fn_800067D0(e->group794, e->flags8C & 0x80000, &e->transform.position, &e->transform.rotation, NULL,
                        &screen, NULL, 0);
            fn_8019D768(screen, &screen);
            if (512.0f - dt * 20.0f < screen.x || dt * 20.0f > screen.x) {
                e->state92++;
            }
        }
        fn_80061674(e);
        fn_800E36CC(e);
        break;
    case 2:
        fn_800FE8C0(e, 3, 0);
        break;
    }
}
