#include "game.h"
#include "game_entity.h"

/* On a closed path (flag 0x40000000 of flagsA8C) keeps the z of position between 0 and the path's period. previous,
   if given, moves by the same amount. */
void fn_8000783C(GameVec3 *position, GameVec3 *previous)
{
    if (lbl_803381B0->flagsA8C & 0x40000000) {
        if (position->z >= lbl_803381B0->period) {
            position->z -= lbl_803381B0->period;
            if (previous != NULL) {
                previous->z -= lbl_803381B0->period;
            }
        }
        if (position->z < 0.0f) {
            position->z += lbl_803381B0->period;
            if (previous != NULL) {
                previous->z += lbl_803381B0->period;
            }
        }
    }
}

/* On a closed path, moves the z of position by one period when it is more than half a period away from the player's
   position184. Does the same for previous, if given. */
void fn_800078C0(GameVec3 *position, GameVec3 *previous)
{
    GameEntity *player = &lbl_802C6280;
    f32 half = lbl_803381B0->period * 0.5f;
    f32 distance;

    if (!(lbl_803381B0->flagsA8C & 0x40000000)) {
        return;
    }
    distance = position->z - player->position184.z;
    if (distance > half) {
        position->z -= lbl_803381B0->period;
    }
    if (distance < -half) {
        position->z += lbl_803381B0->period;
    }
    if (previous != NULL) {
        distance = previous->z - player->position184.z;
        if (distance > half) {
            previous->z -= lbl_803381B0->period;
        }
        if (distance < -half) {
            previous->z += lbl_803381B0->period;
        }
    }
}

/* Returns a - b. On a closed path the result is wrapped to less than half a period either way, in at most 100000 steps
   for each direction. */
f32 fn_80007970(f32 a, f32 b)
{
    s32 i;

    a -= b;
    if (lbl_803381B0->flagsA8C & 0x40000000) {
        for (i = 0; i < 100000; i++) {
            if (a >= lbl_803381B0->period * 0.5f) {
                a -= lbl_803381B0->period;
            } else {
                break;
            }
        }
        for (i = 0; i < 100000; i++) {
            if (a <= -(lbl_803381B0->period * 0.5f)) {
                a += lbl_803381B0->period;
            } else {
                break;
            }
        }
    }
    return a;
}
