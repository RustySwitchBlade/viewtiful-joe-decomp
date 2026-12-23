#include "game.h"
#include "game_entity.h"

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

int fn_8002DCF4(GameEntity *entity);
f32 fn_80032DE0(GameEntity *entity);
void fn_800FE8C0(GameEntity *entity, s32 a, s32 b);
int fn_80129E1C(GameEntity *entity, int sound, int b);
void PSVECScale(GameVec3 *src, GameVec3 *dst, f32 scale);
void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *ab);

/* State handler, switched on 0x92: places the entity at the x of lbl_802C6280 less 500 and one of a few
   heights, moves it by offset268 until x is positive, then keeps moving it while valueA4 counts down. */
void fn_800AAB80(GameEntity *e)
{
    f32 dt = lbl_803381B0->value52484;
    int side;

    switch (e->state92) {
    case 0:
        side = fn_8002DCF4(&lbl_802C6280);
        fn_80129E1C(e, 5, 0);
        e->flags8C &= ~0x9000;
        e->value78 = 1.2f;
        e->value7C = 1.2f;
        e->scale80 = 1.2f;
        e->flags7A8 &= ~1;
        e->transform.position = lbl_802C6280.transform.position;
        e->transform.position.x -= 500.0f;
        if (lbl_803381B0->flagsA78 & 0x800000) {
            e->transform.position.x -= lbl_803381B0->value1BC8;
        }
        if (e->mode9BA == 0) {
            if (side == 0 || side == 1) {
                if (e->transform.position.y <= 300.0f) {
                    e->transform.position.y = 380.0f;
                } else if (e->transform.position.y <= 600.0f) {
                    e->transform.position.y = 580.0f;
                } else {
                    e->transform.position.y = 880.0f;
                }
            } else {
                if (e->transform.position.y <= 300.0f) {
                    e->transform.position.y = 380.0f;
                } else if (e->transform.position.y <= 600.0f) {
                    e->transform.position.y = 580.0f;
                } else {
                    e->transform.position.y = 880.0f;
                }
            }
        } else {
            if (side == 1 || side == 2) {
                if (e->transform.position.y <= 300.0f) {
                    e->transform.position.y = 380.0f;
                } else if (e->transform.position.y <= 600.0f) {
                    e->transform.position.y = 580.0f;
                } else {
                    e->transform.position.y = 880.0f;
                }
            } else {
                if (e->transform.position.y <= 300.0f) {
                    e->transform.position.y = 380.0f;
                } else if (e->transform.position.y <= 600.0f) {
                    e->transform.position.y = 680.0f;
                } else {
                    e->transform.position.y = 880.0f;
                }
            }
        }
        if (e->mode9BA == 0) {
            e->transform.position.z -= 800.0f;
            e->offset268.z = 18.0f;
            e->transform.rotation.y = 0.4537856f;
        } else {
            e->transform.position.z += 800.0f;
            e->offset268.z = -18.0f;
            e->transform.rotation.y = 2.687807f;
        }
        e->offset268.x = 6.0f;
        e->offset268.y = 0.0f;
        e->value218 = 0.05f;
        e->state92++;
        break;
    case 1: {
        GameVec3 step = e->offset268;

        PSVECScale(&step, &step, dt);
        PSVECAdd(&e->transform.position, &step, &e->transform.position);
        if (e->transform.position.x > 0.0f) {
            e->value78 = 1.0f;
            e->value7C = 1.0f;
            e->scale80 = 1.0f;
            e->flags7A8 |= 1;
            e->offset268.x = 0.0f;
            if (e->mode9BA == 0) {
                e->transform.rotation.y = 0.0f;
            } else {
                e->transform.rotation.y = 3.1415927f;
            }
            e->valueA4 = 60.0f;
            e->value218 = 0.3f;
            e->state92++;
        }
        break;
    }
    case 2: {
        GameVec3 step;
        f32 limit;

        e->valueA4 -= dt;
        step = e->offset268;
        PSVECScale(&step, &step, dt);
        PSVECAdd(&e->transform.position, &step, &e->transform.position);
        switch (e->state95) {
        case 0:
        case 1:
            limit = lbl_803381B0->period * 0.5f * 0.9f;
            if (ABS(fn_80032DE0(e)) > limit) {
                fn_800FE8C0(e, 1, 0);
            }
            break;
        default:
            if (e->valueA4 < 0.0f) {
                e->state92 = 0;
            }
            break;
        }
        break;
    }
    }
}
