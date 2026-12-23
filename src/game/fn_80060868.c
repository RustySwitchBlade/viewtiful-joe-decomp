#include "game.h"

extern u8 lbl_802180DC[];
extern GameVec3 lbl_802C62E0;

s32 fn_800E348C(GameEntity *, s32, s32, u32, s32);
s32 fn_800E36CC(GameEntity *);
void fn_800DD9A0(GameEntity *, const void *);
void fn_800EA3D0(GameVec3 *, GameVec3 *);
void PSVECSubtract(GameVec3 *, GameVec3 *, GameVec3 *);
f32 PSVECMag(GameVec3 *);
void PSVECScale(GameVec3 *, GameVec3 *, f32);
void PSVECAdd(GameVec3 *, GameVec3 *, GameVec3 *);
void fn_8006186C(GameEntity *);
void fn_800FE8C0(GameEntity *, s32, s32);

/* State handler on state92: 0 sets up, 1 moves toward the point at 0x7C4 until it is near it,
 * then aims the direction at 0x7AC at lbl_802C62E0; 2 moves along that direction. */
void fn_80060868(GameEntity *e) {
    f32 dt = lbl_803381B0->value52484;
    GameVec3 step;

    e->valueA4 += dt;
    switch (e->state92) {
    case 0:
        fn_800E348C(e, 0, 0, 0x80000001, 2);
        e->value78 = 0.8f;
        e->value7C = 0.8f;
        e->scale80 = 0.8f;
        e->valueA4 = 0.0f;
        *(GameVec3 *)&e->value25C = e->transform.position;
        e->state92++;
        break;
    case 1: {
        f32 distance;
        f32 limit;
        fn_800E36CC(e);
        e->value7C4 = e->transform.position.x;
        PSVECSubtract((GameVec3 *)&e->value7C4, &e->transform.position, &step);
        fn_800EA3D0(&step, (GameVec3 *)&e->value7AC);
        PSVECScale((GameVec3 *)&e->value7AC, &step, dt * e->offset268.x * 1.5f);
        PSVECAdd(&e->transform.position, &step, &e->transform.position);
        PSVECSubtract((GameVec3 *)&e->value7C4, &e->transform.position, &step);
        distance = PSVECMag(&step);
        limit = e->offset268.x * 1.5f;
        if (limit >= (distance < 0.0f ? -distance : distance)) {
            e->value78 = 1.0f;
            e->value7C = 1.0f;
            e->scale80 = 1.0f;
            e->transform.position = *(GameVec3 *)&e->value7C4;
            e->referenceY = -32000.0f;
            e->flags8C &= ~0x2000;
            e->flags174 &= ~0x300000;
            PSVECSubtract(&lbl_802C62E0, (GameVec3 *)&e->value7C4, &step);
            fn_800EA3D0(&step, (GameVec3 *)&e->value7AC);
            e->state92++;
        }
        break;
    }
    case 2:
        fn_800E36CC(e);
        fn_800DD9A0(e, lbl_802180DC);
        PSVECScale((GameVec3 *)&e->value7AC, &step, dt * e->offset268.x);
        PSVECAdd(&e->transform.position, &step, &e->transform.position);
        fn_8006186C(e);
        PSVECAdd(&e->transform.position, &step, &step);
        if (e->flags174 & 0x300020) fn_800FE8C0(e, 3, 0);
        break;
    }
}
