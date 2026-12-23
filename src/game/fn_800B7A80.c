#include "game.h"
#include "game_entity.h"

f32 fn_800E90A4(const GameVec3 *a, const GameVec3 *b);
f32 fn_800E9124(const GameVec3 *a, const GameVec3 *b);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
void fn_800F89C4(GameMatrix m, GameVec3 rotation);
void fn_800FE8C0(GameEntity *e, s32 a, s32 b);
void PSMTXMultVec(GameMatrix m, GameVec3 *in, GameVec3 *out);
f32 sqrtf(f32 x);

/* Turns rotation.x, by at most value7C8 * value52484, towards a point 30 above lbl_802C6280's position, and moves the
 * entity 6.75 * value52484 along it. Calls fn_800FE8C0(e, 3, 0) instead once valueA4 has run down to 0, position.y is
 * not between referenceY and limit2E0, or the point is less than 100 away. */
void fn_800B7A80(GameEntity *e)
{
    f32 step = lbl_803381B0->value52484;
    GameMatrix m;
    GameVec3 v = lbl_802C6280.transform.position;
    f32 distance;
    f32 turn;

    v.y += 30.000002f;
    distance = sqrtf(fn_800E90A4(&e->transform.position, &v));
    e->valueA4 -= step;
    if (e->valueA4 <= 0.0f || e->transform.position.y >= e->limit2E0 || e->transform.position.y <= e->referenceY
        || distance < 100.0f) {
        fn_800FE8C0(e, 3, 0);
        return;
    }
    e->value7C8 += 0.01f;
    turn = -fn_800E9124(&e->transform.position, &v);
    turn = fn_800E93E8(e->transform.rotation.x, turn, e->value7C8 * step);
    e->transform.rotation.x += turn;
    while (e->transform.rotation.x >= GAME_PI) e->transform.rotation.x -= GAME_TAU;
    while (e->transform.rotation.x <= -GAME_PI) e->transform.rotation.x += GAME_TAU;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = step * 6.75f;
    fn_800F89C4(m, e->transform.rotation);
    PSMTXMultVec(m, &v, &v);
    e->transform.position.x += v.x;
    e->transform.position.y += v.y;
    e->transform.position.z += v.z;
}
