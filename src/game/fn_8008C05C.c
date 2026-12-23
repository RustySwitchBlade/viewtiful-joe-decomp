#include "game.h"
#include "game_entity.h"

typedef struct Walker {
    GameTransform transform;
    u8 pad78[0x92 - 0x78];
    u8 state92;
    u8 pad93[0xA8 - 0x93];
    f32 valueA8;
    u8 padAC[0xB0 - 0xAC];
    f32 timerB0;
    u8 padB4[0x7A8 - 0xB4];
    u32 flags7A8;
    GameVec3 start7AC;
    GameVec3 middle7B8;
    GameVec3 target7C4;
} Walker;

/* Moves the entity in y and z from its current position to target7C4 along a quadratic curve, with x set to 0. The
   curve's control point middle7B8 lies 600 above the higher end; at the end it sets a flag in the game's flagsAAC and in flags7A8. */
void fn_8008C05C(Walker *e)
{
    f32 step = lbl_803381B0->value52484;
    f32 t, s;

    switch (e->state92) {
    case 0:
        e->flags7A8 |= 0x20;
        e->valueA8 = 1.0f / e->valueA8;
        e->middle7B8.x = 0.0f;
        if (e->transform.position.y > e->target7C4.y) {
            e->middle7B8.y = e->transform.position.y + 600.0f;
        } else {
            e->middle7B8.y = e->target7C4.y + 600.0f;
        }
        e->middle7B8.z = e->transform.position.z + (e->target7C4.z - e->transform.position.z) * 0.5f;
        e->start7AC = e->transform.position;
        e->state92++;
        break;
    case 1:
        e->flags7A8 |= 0x20;
        t = e->timerB0;
        s = 1.0f - t;
        e->transform.position.x = 0.0f;
        e->transform.position.y = s * s * e->start7AC.y + 2.0f * t * s * e->middle7B8.y + t * t * e->target7C4.y;
        e->transform.position.z = s * s * e->start7AC.z + 2.0f * t * s * e->middle7B8.z + t * t * e->target7C4.z;
        e->timerB0 += e->valueA8 * step;
        if (e->timerB0 >= 1.0f) {
            e->state92++;
        }
        break;
    case 2:
        if (lbl_803381B0->flagsA8C & 0x100) {
            lbl_803381B0->flagsAAC |= 0x800000;
        } else {
            lbl_803381B0->flagsAAC |= 0x2000000;
        }
        e->flags7A8 |= 0x80000000;
        break;
    }
}
