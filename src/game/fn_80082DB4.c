#include "game.h"
#include "game_entity.h"

/* flags17C as an array of bits, numbered from the top bit of the first word. */
typedef struct {
    u32 words[2];
} EntityBits;
#define BITS17C(e) ((EntityBits *)&(e)->flags17C)

int fn_80129E1C(GameEntity *entity, int sound, int b);
void fn_800F89C4(GameMatrix m, GameVec3 angles);
void PSMTXMultVec(GameMatrix m, GameVec3 *in, GameVec3 *out);
void fn_800FE8D8(GameEntity *entity, int a, int b, int c, int d);
GameWorldObject *fn_800C503C(int type, int a, u32 b, int c);

/* state92 0 raises value7B4 by a tenth per call until it passes 4.5; state92 1 counts valueA8 up to 60, then sets state95
   and calls fn_800FE8D8. Every call then moves the byte at 0x274 toward 0xFF and those at 0x275 and 0x276 toward 0x80,
   and moves the entity by value7B4 (three times that once state95 is set) along its rotation. It clears the bit of
   flags17C that countA2 names, steps countA2 through 1, 2 and 3 and sets the new bit. Each time timerB0 passes a sixtieth
   of timerAC, or 3 if that is larger, it makes an object with fn_800C503C. */
void fn_80082DB4(GameEntity *e) {
    f32 dt = lbl_803381B0->value52484;
    GameMatrix matrix;
    GameVec3 offset;
    GameWorldObject *object;
    u32 interval;

    switch (e->state92) {
    case 0:
        if (e->value7B4 > 4.5f) {
            fn_80129E1C(e, 0, 0);
            e->value78 = 1.0f;
            e->value7C = 1.0f;
            e->scale80 = 1.0f;
            e->value7B4 = 4.5f;
            e->valueA8 = 0.0f;
            e->state92++;
        } else {
            e->value7B4 *= 1.1f;
        }
        e->flags8C |= 0x1000;
        break;
    case 1:
        e->valueA8 += dt;
        if ((u32)e->valueA8 > 59) {
            e->flags7A8 |= 0x10;
            e->state830 = 0;
            e->state95 = 1;
            e->timerAC = 0.0f;
            fn_800FE8D8(e, 1, 2, 2, 2);
        }
        break;
    }

    e->flags8C |= 0x10;
    if (e->value274 < 0xF9) {
        e->value274 += dt * 6.0f;
    }
    if (e->value274 > 0xF9) {
        e->value274 = 0xFF;
    }
    if (e->value275 > 0x80) {
        e->value275 -= dt * 6.0f;
        if (e->value275 < 0x80) {
            e->value275 = 0x80;
        }
    } else if (e->value275 < 0x80) {
        e->value275 += dt * 6.0f;
        if (e->value275 > 0x80) {
            e->value275 = 0x80;
        }
    }
    if (e->value276 > 0x80) {
        e->value276 -= dt * 6.0f;
        if (e->value276 < 0x80) {
            e->value276 = 0x80;
        }
    } else if (e->value276 < 0x80) {
        e->value276 += dt * 6.0f;
        if (e->value276 > 0x80) {
            e->value276 = 0x80;
        }
    }
    e->alpha277 = 0xFF;

    offset.x = 0.0f;
    offset.y = 0.0f;
    if (e->state95 == 0) {
        offset.z = e->value7B4 * dt;
    } else {
        offset.z = e->value7B4 * 3.0f * dt;
    }
    fn_800F89C4(matrix, e->transform.rotation);
    PSMTXMultVec(matrix, &offset, &offset);
    e->transform.position.x += offset.x;
    e->transform.position.y += offset.y;
    e->transform.position.z += offset.z;

    BITS17C(e)->words[e->countA2 >> 5] &= ~(0x80000000 >> (e->countA2 & 31));
    e->countA2 = (e->countA2 + 1) & 3;
    if (e->countA2 == 0) {
        e->countA2++;
    }
    BITS17C(e)->words[e->countA2 >> 5] |= 0x80000000 >> (e->countA2 & 31);
    BITS17C(e)->words[0] |= 0x80000000;

    interval = e->timerAC;
    interval /= 60;
    if (interval < 3) {
        interval = 3;
    }
    e->timerB0 += dt;
    if ((u32)e->timerB0 > interval) {
        object = fn_800C503C(0x823C, 1, e->value84, 0);
        if (object != NULL) {
            object->flagsD0 |= 0x2000;
            object->position.z = -80.0f;
            object->position90.z = 1.5f;
            object->vector58.y = 2.0f;
            object->value9C = 0.1f;
            if (e->transform.rotation.x < 0.0f) {
                if (e->transform.rotation.x < -1.5707964f) {
                    object->flagsD0 |= 4;
                    object->vector58.z = 5.0f;
                } else {
                    object->vector58.z = -5.0f;
                }
            } else {
                if (e->transform.rotation.x > 1.5707964f) {
                    object->flagsD0 |= 4;
                    object->vector58.z = 5.0f;
                } else {
                    object->vector58.z = -5.0f;
                }
            }
        }
        e->timerB0 = 0.0f;
    }
}
