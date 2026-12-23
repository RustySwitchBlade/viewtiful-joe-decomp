#include "game.h"

#define PI 3.1415927f
#define TAU 6.2831855f
#define WRAP(a) while ((a) >= PI) (a) -= TAU; while ((a) <= -PI) (a) += TAU

int fn_800E348C(GameEntity *, int, int, int, int);
int fn_800E36CC(GameEntity *);
void fn_800FE808(GameEntity *, f32, f32);
void fn_800EA3D0(GameVec3 *, GameVec3 *);
void PSVECSubtract(const GameVec3 *a, const GameVec3 *b, GameVec3 *ab);
f32 PSVECDotProduct(const GameVec3 *a, const GameVec3 *b);
f32 acosf(f32);
void fn_800DD9A0(void *, void *);
void fn_800FE8C0(GameEntity *, int, int);

extern u8 lbl_80217FD8[];

const GameVec3 lbl_801FB000 = {0.0f, 0.0f, 1.0f}; /* also used by fn_8005F4DC */

/* State 0 stores PI - rotation.x in value7AC and starts angle7B0, the y step, at 22. State 1 turns rotation.x
   to -1.7. State 2 moves the entity, sets rotation.x from the angle between the z axis and the direction to
   the position at value25C, and ends once the entity is less than 135 above referenceY. State 3 turns
   rotation.x back to 0, and state 4 waits for valueA4 to run out */
void fn_8005DCE4(GameEntity *e) {
    f32 step = lbl_803381B0->value52484;
    GameVec3 axis = lbl_801FB000;
    GameVec3 delta;
    f32 dot;

    switch (e->state92) {
    case 0:
        fn_800E348C(e, 0, 0, 0x11, 6);
        e->valueA4 = 30.0f;
        e->value7AC = e->transform.rotation.x * -1.0f + PI;
        WRAP(e->value7AC);
        e->angle7B0 = 22.0f;
        e->state92++;
    case 1:
        if (e->transform.rotation.x < -1.7f) {
            e->transform.rotation.x += 0.08f;
            if (e->transform.rotation.x > -1.8f) {
                e->transform.rotation.x = -1.7f;
            }
        } else if (e->transform.rotation.x > -1.7f) {
            e->transform.rotation.x -= 0.08f;
            if (e->transform.rotation.x < -1.8f) {
                e->transform.rotation.x = -1.7f;
            }
        }
        WRAP(e->transform.rotation.x);
        if (e->transform.rotation.x == -1.7f) {
            e->state92++;
        }
        break;
    case 2:
        fn_800FE808(e, step * 4.0f, e->transform.rotation.y);
        e->transform.position.y += e->angle7B0 * step;
        e->angle7B0 += step * 1.4f;
        e->angle7B0 -= step * 1.8f;
        PSVECSubtract(&e->transform.position, (GameVec3 *)&e->value25C, &delta);
        fn_800EA3D0(&delta, &delta);
        dot = PSVECDotProduct(&axis, &delta);
        if (dot < -1.0f) {
            dot = -1.0f;
        }
        if (dot > 1.0f) {
            dot = 1.0f;
        }
        if (e->value260 - e->transform.position.y > 0.0f) {
            e->transform.rotation.x = acosf(dot);
        } else {
            e->transform.rotation.x = -acosf(dot);
        }
        if (e->transform.rotation.y > 0.0f) {
            e->transform.rotation.x = e->transform.rotation.x * -1.0f + PI;
        }
        WRAP(e->transform.rotation.x);
        if (e->transform.position.y < e->referenceY + 35.0f + 100.0f) {
            e->transform.position.y = e->referenceY + 35.0f + 100.0f;
            e->state92++;
        } else {
            fn_800DD9A0(e, lbl_80217FD8);
        }
        break;
    case 3:
        if (e->transform.rotation.x > 0.0f) {
            e->transform.rotation.x -= 0.12f;
            if (e->transform.rotation.x <= 0.0f) {
                e->transform.rotation.x = 0.0f;
                e->valueA4 = 30.0f;
                e->state92++;
            }
        } else if (e->transform.rotation.x < 0.0f) {
            e->transform.rotation.x += 0.12f;
            if (e->transform.rotation.x >= 0.0f) {
                e->transform.rotation.x = 0.0f;
                e->valueA4 = 30.0f;
                e->state92++;
            }
        }
        fn_800DD9A0(e, lbl_80217FD8);
        break;
    case 4:
        e->valueA4 -= step;
        if (e->valueA4 <= 0.0f) {
            fn_800FE8C0(e, 1, 1);
        }
        break;
    }
    fn_800E36CC(e);
}
