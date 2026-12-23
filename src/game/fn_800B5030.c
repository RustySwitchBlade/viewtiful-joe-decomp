#include "game.h"
#include "game_entity.h"

s32 fn_80005378(s32, s32, f32);
void fn_800067D0(s8 group, u32 flag, const GameVec3 *position, const GameVec3 *rotation, const GameVec3 *a,
                 GameVec3 *b, GameVec3 *c, s32 d);
int fn_800A42C4(GameEntity *entity, u32 a, int b, u32 flags, int c);
int fn_800E36CC(void *object);
f32 fn_800E9F74(f32 value, int mode);
void fn_800FE808(GameEntity *entity, f32 speed, f32 angle);
void fn_800FE8C0(GameEntity *entity, int a, int b);
int fn_80129E1C(GameEntity *entity, int sound, int b);
void fn_8019BF80(s32);
u32 fn_8019D630(void);
void fn_8019D768(GameVec3, GameVec3 *);

#define PI 3.1415927f

/* Runs the state92 steps 0-8 and moves along rotation.y by speed7F0. */
void fn_800B5030(GameEntity *e) {
    f32 step = lbl_803381B0->value52484;
    GameVec3 v;

    switch (e->state92) {
    case 0:
        e->flags8C &= ~0x8000;
        e->flags7A8 |= 0x10;
        e->state830 = 0;
        if (e->target820.z > e->transform.position.z) {
            e->transform.rotation.y = 0.0f;
        } else {
            e->transform.rotation.y = PI;
        }
        e->state7E7 = 2;
        e->value7EC = 20.8f;
        e->speed7F0 = -16.8f;
        e->flags7E8 = 0x80000100;
        fn_800A42C4(e, 0x3B, 0, 1, 0x14);
        fn_80129E1C(e, 0x11, 1);
        e->state92++;
    case 1:
        fn_800E36CC(e);
        fn_800E36CC(e);
        fn_800067D0(e->group794, e->flags8C & 0x80000, &e->transform.position, &e->transform.rotation, NULL, &v,
                    NULL, 0);
        fn_8019D768(v, &v);
        if (512.0f - step * 20.0f < v.x || step * 20.0f > v.x) {
            e->state92++;
        }
        break;
    case 2:
        e->value7EC = step * 1.8f;
        e->speed7F0 = 0.0f;
        fn_80005378(2, 0xC, 15.0f);
        e->flags8C |= 0x8000;
        e->flags7A8 &= ~0x10;
        e->state830 = 0;
        fn_8019BF80(0xC);
        e->state92++;
        break;
    case 3:
        e->value7EC = 8.0f;
        e->speed7F0 = 3.0f;
        e->state92++;
        break;
    case 4:
        fn_800E36CC(e);
        if (e->transform.position.y <= e->referenceY) {
            e->state92++;
        }
        break;
    case 5:
        fn_800A42C4(e, 0x38, 0, 4, 1);
        e->state92++;
    case 6:
        if (fn_800E36CC(e) != 0) {
            e->timerAC = (s32)(fn_8019D630() & 7);
            e->state92++;
        }
        break;
    case 7:
        fn_800E36CC(e);
        e->timerAC = fn_800E9F74(e->timerAC - step, 2);
        if (e->timerAC <= 0.0f) {
            fn_800A42C4(e, 0x39, 0, 0, 8);
            e->state92++;
        }
        break;
    case 8:
        if (fn_800E36CC(e) != 0) {
            fn_800FE8C0(e, 1, 0);
        }
        break;
    }

    e->value7EC += step * (e->value7EC > 0.0f ? 1.4f : 0.7f);
    fn_800FE808(e, e->speed7F0 * step, e->transform.rotation.y);
}
