#include "game.h"

f32 fn_800E90A4(const GameVec3 *a, const GameVec3 *b);
f32 fn_800E90EC(const GameVec3 *a, const GameVec3 *b);
f32 sqrtf(f32);

f32 fn_8012A898(const GameVec3 *target, u32 flags) {
    GameEntity *player = &lbl_802C6280;
    f32 result = 0.0f;
    f32 near = 500.0f;
    f32 far = 1500.0f;
    f32 distance;

    if (flags & 0x80) {
        near *= 2.0f;
        far *= 2.0f;
    }
    if (flags & 0x100) {
        near *= 4.0f;
        far *= 4.0f;
    }
    if (flags & 0x20) {
        distance = sqrtf(fn_800E90EC((GameVec3 *)&player->vector19C, target));
    } else {
        distance = sqrtf(fn_800E90A4((GameVec3 *)&player->vector19C, target));
    }
    if (distance < near) {
        result = 1.0f;
    }
    if (distance >= near && distance < far) {
        result = ((far - near) - (distance - near)) / (far - near);
    }
    if (distance >= far) {
        result = 0.0f;
    }
    return result;
}

/* Unreferenced constant left in the pool (likely from a function the linker stripped). */
const f32 lbl_80206564 __attribute__((section(".rodata"))) = 0.0f;
