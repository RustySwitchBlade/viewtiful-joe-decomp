#include "game.h"

void PSVECSubtract(const GameVec3 *a, const GameVec3 *b, GameVec3 *out);
void fn_800EA3D0(GameVec3 *input, GameVec3 *output);
f32 PSVECDotProduct(const GameVec3 *a, const GameVec3 *b);
f32 acosf(f32 x);

/* Points the entity along the line from value25C..value264 to its position: rotation.y is 0 or pi, by whether it is
 * above or below value260, and rotation.x is minus the angle to the z axis, plus pi when below, wrapped to -pi..pi. */
void fn_8006186C(GameEntity *e) {
    GameVec3 forward = {0.0f, 0.0f, 1.0f};
    GameVec3 dir;
    f32 dot;

    PSVECSubtract(&e->transform.position, (const GameVec3 *)&e->value25C, &dir);
    fn_800EA3D0(&dir, &dir);
    dot = PSVECDotProduct(&forward, &dir);
    if (dot < -1.0f) {
        dot = -1.0f;
    }
    if (dot > 1.0f) {
        dot = 1.0f;
    }
    if (e->value260 - e->transform.position.y > 0.0f) {
        e->transform.rotation.y = 3.1415927f;
        e->transform.rotation.x = acosf(dot);
    } else {
        e->transform.rotation.y = 0.0f;
        e->transform.rotation.x = -acosf(dot);
    }
    if (e->transform.rotation.y > 0.0f) {
        e->transform.rotation.x = -e->transform.rotation.x + 3.1415927f;
    }
    while (e->transform.rotation.x >= 3.1415927f) {
        e->transform.rotation.x -= 6.2831855f;
    }
    while (e->transform.rotation.x <= -3.1415927f) {
        e->transform.rotation.x += 6.2831855f;
    }
}
