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

/* State handler on state92: 0 turns toward target820 and sets the speeds; 1 goes to 2 once state2C0 or a flag is
 * set, the projected x is below 20 * value52484 or above 512 less that, state7E7 is 0, or the entity is down at
 * referenceY; 2 calls fn_800FE8C0.
 * Every call also moves the entity along its facing angle. */
void fn_80061058(GameEntity *e) {
    f32 dt = lbl_803381B0->value52484;
    GameVec3 screen;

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
        e->state7E7 = 2;
        e->value7EC = 24.0f;
        e->speed7F0 = -16.8f;
        e->flags7E8 = 0x80000100;
        e->state2C0 = 0;
        e->state92++;
    case 1:
        if (e->state2C0 != 0 || (e->flags174 & 0x20)) {
            e->state92 = 2;
        } else {
            fn_800067D0(e->group794, e->flags8C & 0x80000, &e->transform.position, &e->transform.rotation, NULL,
                        &screen, NULL, 0);
            fn_8019D768(screen, &screen);
            if (512.0f - dt * 20.0f < screen.x || dt * 20.0f > screen.x) {
                e->state92 = 2;
            }
        }
        if (e->transform.position.y <= e->referenceY || e->state7E7 == 0) {
            e->state92 = 2;
        }
        fn_80061674(e);
        break;
    case 2:
        fn_800FE8C0(e, 3, 0);
        break;
    }
    fn_800E36CC(e);
    e->value7EC += dt * (e->value7EC > 0.0f ? 1.4f : 0.7f);
    fn_800FE808(e, e->speed7F0 * dt, e->transform.rotation.y);
}
