#include "game.h"
#include "game_entity.h"

/* flags17C as an array of bits, numbered from the top bit of the first word. */
typedef struct {
    u32 words[2];
} EntityBits;
#define BITS17C(e) ((EntityBits *)&(e)->flags17C)

int fn_80129E1C(GameEntity *entity, int sound, int b);
void fn_800FE8D8(GameEntity *entity, int a, int b, int c, int d);
GameWorldObject *fn_800C503C(int type, int a, u32 b, int c);

/* state92 0 sets the entity up and goes on into state92 1. State92 1 adds value7AC to rotation.x, wraps the angle into
   -pi to pi, and lowers value7AC by a hundredth; from the call where it is no longer positive, it calls fn_800FE8D8.
   Every call then does the same as the end of fn_80082DB4, without moving the entity: it moves the byte at 0x274 toward
   0xFF and those at 0x275 and 0x276 toward 0x80, clears the bit of flags17C that countA2 names, steps countA2 through 1,
   2 and 3 and sets the new bit. Each time timerB0 reaches 4 it makes an object with fn_800C503C. */
void fn_800833E0(GameEntity *e) {
    f32 dt = lbl_803381B0->value52484;
    GameWorldObject *object;

    switch (e->state92) {
    case 0:
        e->flags7A8 |= 0x10;
        e->state830 = 0;
        e->state95 = 1;
        e->timerAC = 0.0f;
        e->flags7A8 |= 1;
        e->flags8C |= 0x1000;
        e->value7AC = 0.4f;
        e->value7B4 = 4.5f;
        fn_80129E1C(e, 2, 0);
        e->state92++;
    case 1:
        e->transform.rotation.x += e->value7AC;
        while (e->transform.rotation.x >= 3.1415927f) {
            e->transform.rotation.x -= 6.2831855f;
        }
        while (e->transform.rotation.x <= -3.1415927f) {
            e->transform.rotation.x += 6.2831855f;
        }
        e->value7AC -= 0.01f;
        if (e->value7AC <= 0.0f) {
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

    BITS17C(e)->words[e->countA2 >> 5] &= ~(0x80000000 >> (e->countA2 & 31));
    e->countA2 = (e->countA2 + 1) & 3;
    if (e->countA2 == 0) {
        e->countA2++;
    }
    BITS17C(e)->words[e->countA2 >> 5] |= 0x80000000 >> (e->countA2 & 31);
    BITS17C(e)->words[0] |= 0x80000000;

    e->timerB0 += dt;
    if ((u32)e->timerB0 > 3) {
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
