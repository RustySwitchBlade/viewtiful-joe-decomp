#include "game.h"

void fn_800DD9A0(GameEntity *entity, const void *table);
void fn_800FE8C0(GameEntity *entity, int a, int b);
struct HitRecord *fn_800FE970(GameEntity *target, GameEntity *entity, s32 bone, GameVec3 *offset,
                              f32 radius, u32 flags, s8 power);

extern u8 lbl_8022553C[];

/* Sets bits 0x3700 of flags8C, passes the entity and its table to fn_800DD9A0, sets the z speed (value7B4)
   and enters state 1. */
void fn_800EC37C(GameEntity *e) {
    e->flags8C |= 0x3700;
    fn_800DD9A0(e, lbl_8022553C);
    e->value7B4 = 20.0f;
    fn_800FE8C0(e, 1, 0);
}

/* Moves the entity by its y and z speeds (angle7B0 and value7B4), lowering both to a minimum, unless bit 0x2000 of
   flagsA80 is set. Enters state 2 when y is below 300 or state2C0 is set, else calls fn_800FE970 on the player. */
void fn_800EC3D8(GameEntity *e) {
    GameEntity *player = &lbl_802C6280;
    f32 dt = lbl_803381B0->value52484;

    if (!(lbl_803381B0->flagsA80 & 0x2000)) {
        e->angle7B0 -= dt * 1.4399999f;
        if (e->angle7B0 < -22.0f) {
            e->angle7B0 = -22.0f;
        }
        e->transform.position.y += e->angle7B0 * dt;
        e->transform.position.z += e->value7B4 * dt;
        e->value7B4 -= dt * 0.5f;
        if (e->value7B4 < 4.0f) {
            e->value7B4 = 4.0f;
        }
    }
    if (e->transform.position.y < 300.0f) {
        e->angle7B0 = 0.0f;
        fn_800FE8C0(e, 2, 1);
    } else if (e->state2C0) {
        fn_800FE8C0(e, 2, 0);
    } else {
        GameVec3 offset;

        offset.x = 0.0f;
        offset.y = -10.0f;
        offset.z = 10.0f;
        fn_800FE970(player, e, 0, &offset, 15.0f, 0x10004000, 10);
    }
}
