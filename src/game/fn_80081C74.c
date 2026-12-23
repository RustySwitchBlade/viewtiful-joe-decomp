#include "game.h"
#include "game_entity.h"

/* flags17C as an array of bits, numbered from the top bit of the first word. */
typedef struct {
    u32 words[2];
} EntityBits;
#define BITS17C(e) ((EntityBits *)&(e)->flags17C)

f32 sinf(f32 angle);
int fn_80129E1C(GameEntity *entity, int sound, int b);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
void fn_800F89C4(GameMatrix m, GameVec3 angles);
void PSMTXMultVec(GameMatrix m, GameVec3 *in, GameVec3 *out);
void fn_800FE8D8(GameEntity *entity, int a, int b, int c, int d);
GameWorldObject *fn_800C503C(int type, int a, u32 b, int c);
void fn_800FE8C0(GameEntity *entity, int a, int b);
struct HitRecord *fn_800FE970(GameEntity *target, GameEntity *entity, s32 bone, GameVec3 *offset,
                              f32 radius, u32 flags, s8 power);
void fn_800DD9A0(GameEntity *entity, const void *table);
GameEntity *fn_800A1D10(GameEntity *entity);
GameEntity *fn_8019D610(u32 id, int a);
f32 fn_800E9124(const GameVec3 *a, const GameVec3 *b);
extern const u8 lbl_8021B048[];

/* State92 0 sets the timers and goes on to 1, which moves position.y along a sine wave, raises the scales to 1 and
   counts valueA4 down from 60, calling fn_800FE8C0 at 0. Every call then clears the bit of flags17C that countA2 names, steps countA2 through
   1, 2 and 3 and sets the new bit. Each time timerB0 reaches 6 it makes an object with fn_800C503C. */
void fn_80081C74(GameEntity *e) {
    f32 dt = lbl_803381B0->value52484;
    GameWorldObject *object;

    switch (e->state92) {
    case 0:
        e->countA2 = 0;
        e->valueA4 = 60.0f;
        e->timerB0 = 1000.0f;
        e->angle7B0 = 0.19999999f;
        fn_80129E1C(e, 3, 1);
        e->state92++;
        /* fall through */
    case 1:
        e->angle7B0 += 0.1f;
        while (e->angle7B0 >= 3.1415927f) {
            e->angle7B0 -= 6.2831855f;
        }
        while (e->angle7B0 <= -3.1415927f) {
            e->angle7B0 += 6.2831855f;
        }
        e->transform.position.y += sinf(e->angle7B0) * 0.9f;
        e->value78 += dt * 0.03f;
        if (e->value78 > 1.0f) {
            e->value78 = 1.0f;
        }
        e->value7C += dt * 0.03f;
        if (e->value7C > 1.0f) {
            e->value7C = 1.0f;
        }
        e->scale80 += dt * 0.03f;
        if (e->scale80 > 1.0f) {
            e->scale80 = 1.0f;
        }
        e->valueA4 -= dt;
        if (e->valueA4 <= 0.0f) {
            fn_800FE8C0(e, 1, 1);
        }
        break;
    }

    BITS17C(e)->words[e->countA2 >> 5] &= ~(0x80000000 >> (e->countA2 & 31));
    e->countA2 = (e->countA2 + 1) & 3;
    if (e->countA2 == 0) {
        e->countA2++;
    }
    BITS17C(e)->words[e->countA2 >> 5] |= 0x80000000 >> (e->countA2 & 31);
    BITS17C(e)->words[0] |= 0x80000000;

    e->timerB0 += dt;
    if ((u32)e->timerB0 > 5) {
        object = fn_800C503C(0x823C, 1, e->value84, 0);
        if (object != NULL) {
            object->flagsD0 |= 0x2000;
            object->position.z = -80.0f;
            object->position90.z = 1.0f;
            object->vector58.y = 2.0f;
            object->value9C = 0.05f;
            if (e->transform.rotation.x < 0.0f) {
                if (e->transform.rotation.x < -1.5707964f) {
                    object->flagsD0 |= 4;
                }
            } else if (e->transform.rotation.x > 1.5707964f) {
                object->flagsD0 |= 4;
            }
        }
        e->timerB0 = 0.0f;
    }
}

/* Steps through state92: 0 sets the scales to 1, 1 and 2 raise value7B4 to 4.5 (1 also lowers position.y by
   angle7B0), 3 turns the y rotation to angle2EC, and 4 turns the x rotation to value7AC while position.x moves to 0. Every call then moves the entity by value7B4 along its rotation, clears the bit
   of flags17C that countA2 names, steps countA2 through 1, 2 and 3 and sets the new bit. Each time timerB0 reaches 6
   it makes an object with fn_800C503C. */
void fn_80081FAC(GameEntity *e) {
    f32 dt = lbl_803381B0->value52484;
    GameMatrix matrix;
    GameVec3 offset;
    GameWorldObject *object;
    f32 step;

    switch (e->state92) {
    case 0:
        e->value78 = 1.0f;
        e->value7C = 1.0f;
        e->scale80 = 1.0f;
        e->angle7B0 = 3.0f;
        e->value7B4 = 0.03f;
        e->value7C4 = 5.0f;
        e->countA2 = 0;
        e->timerB0 = 1000.0f;
        fn_80129E1C(e, 4, 0);
        e->state92++;
        /* fall through */
    case 1:
        e->transform.position.y -= e->angle7B0;
        if (e->angle7B0 > 0.0f) {
            e->angle7B0 -= 0.05f;
        } else {
            fn_80129E1C(e, 4, 0);
            e->angle7B0 = 0.0f;
            e->state92++;
        }
        /* fall through */
    case 2:
        e->value78 += dt * 0.03f;
        if (e->value78 > 1.0f) {
            e->value78 = 1.0f;
        }
        e->value7C += dt * 0.03f;
        if (e->value7C > 1.0f) {
            e->value7C = 1.0f;
        }
        e->scale80 += dt * 0.03f;
        if (e->scale80 > 1.0f) {
            e->scale80 = 1.0f;
        }
        if (e->value7B4 > 4.5f) {
            fn_80129E1C(e, 0, 0);
            e->value7B4 = 4.5f;
            e->state92++;
        } else {
            e->value7B4 *= 1.1f;
        }
        break;
    case 3:
        step = fn_800E93E8(e->transform.rotation.y, e->angle2EC, dt * 0.10471976f);
        e->transform.rotation.y += step;
        while (e->transform.rotation.y >= 3.1415927f) {
            e->transform.rotation.y -= 6.2831855f;
        }
        while (e->transform.rotation.y <= -3.1415927f) {
            e->transform.rotation.y += 6.2831855f;
        }
        if (step == 0.0f) {
            if (e->transform.rotation.y > 1.5707964f) {
                e->transform.rotation.x = -e->transform.rotation.x + 3.1415927f;
                e->value7AC = 3.1415927f;
            } else {
                e->value7AC = 0.0f;
            }
            while (e->transform.rotation.x >= 3.1415927f) {
                e->transform.rotation.x -= 6.2831855f;
            }
            while (e->transform.rotation.x <= -3.1415927f) {
                e->transform.rotation.x += 6.2831855f;
            }
            e->transform.rotation.y = 0.0f;
            e->state92++;
        }
        break;
    case 4:
        e->transform.rotation.x += fn_800E93E8(e->transform.rotation.x, e->value7AC, dt * 0.10471976f);
        while (e->transform.rotation.x >= 3.1415927f) {
            e->transform.rotation.x -= 6.2831855f;
        }
        while (e->transform.rotation.x <= -3.1415927f) {
            e->transform.rotation.x += 6.2831855f;
        }
        if (e->transform.position.x <= 0.0f) {
            e->transform.position.x += e->value7C4 * dt;
            if (e->transform.position.x >= 0.0f) {
                e->flags8C |= 0x1000;
                fn_80129E1C(e, 2, 0);
                e->flags7A8 |= 1;
                fn_800FE8D8(e, 1, 2, 2, 0);
            }
        } else {
            e->transform.position.x -= e->value7C4 * dt;
            if (e->transform.position.x <= 0.0f) {
                e->flags8C |= 0x1000;
                fn_80129E1C(e, 2, 0);
                e->flags7A8 |= 1;
                fn_800FE8D8(e, 1, 2, 2, 0);
            }
        }
        break;
    }

    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = e->value7B4 * dt;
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

    e->timerB0 += dt;
    if ((u32)e->timerB0 > 5) {
        object = fn_800C503C(0x823C, 1, e->value84, 0);
        if (object != NULL) {
            object->flagsD0 |= 0x2000;
            object->position.z = -80.0f;
            object->position90.z = 1.0f;
            object->vector58.y = 2.0f;
            object->value9C = 0.05f;
            if (e->transform.rotation.x < 0.0f) {
                if (e->transform.rotation.x < -1.5707964f) {
                    object->flagsD0 |= 4;
                }
            } else if (e->transform.rotation.x > 1.5707964f) {
                object->flagsD0 |= 4;
            }
        }
        e->timerB0 = 0.0f;
    }
}

/* Runs the state in state92 (0 raises value7B4 to 4.5, 1 waits, 2 turns rotation.x towards the player or
   an entity from fn_800A1D10), then moves the entity along its own z axis by value7B4, times 3 when
   state95 is set. */
void fn_8008269C(GameEntity *e) {
    GameEntity *player = &lbl_802C6280;
    f32 dt = lbl_803381B0->value52484;
    f32 turnRate = 0.034906585f;
    GameMatrix matrix;
    GameVec3 move;
    GameEntity *linked;
    GameEntity *part;
    GameWorldObject *object;
    f32 angle;
    u32 interval;

    switch (e->state92) {
    case 0:
        if (e->value7B4 > 4.5f) {
            fn_80129E1C(e, 0, 0);
            e->value78 = 1.0f;
            e->value7C = 1.0f;
            e->scale80 = 1.0f;
            e->value7B4 = 4.5f;
            e->state92++;
            e->valueA8 = 0.0f;
        } else {
            e->value7B4 *= 1.1f;
        }
        break;
    case 1:
        e->valueA8 += dt;
        if ((u32)e->valueA8 > 59) {
            fn_80129E1C(e, 2, 0);
            e->valueA4 = 0.0f;
            e->state92++;
        }
        break;
    case 2:
        if (e->value7B4 < 1.0f) {
            e->state92 = 0;
            break;
        }
        if (e->state95 == 0) {
            e->value7B4 *= 0.93f;
            e->target7B8.x = player->transform.position.x;
            e->target7B8.y = player->transform.position.y + 100.0f;
            e->target7B8.z = player->transform.position.z;
            turnRate *= 3.0f;
        } else {
            linked = fn_800A1D10(e);
            if (linked != NULL) {
                part = fn_8019D610(linked->value84, 0);
                e->target7B8.x = linked->transform.position.x + part->transform.position.x;
                e->target7B8.y = linked->transform.position.y + part->transform.position.y;
                e->target7B8.z = linked->transform.position.z + part->transform.position.z;
                e->value7CC = 0.0f;
            } else {
                e->target7B8.x = player->transform.position.x;
                e->target7B8.y = player->transform.position.y + 100.0f;
                e->target7B8.z = player->transform.position.z;
                e->value7CC += dt;
                if (e->value7CC >= 180.0f) {
                    fn_800FE8C0(e, 3, 0);
                }
            }
            turnRate *= 6.0f;
            e->valueA4 += dt;
            if (e->valueA4 >= 30.0f) {
                fn_80129E1C(e, 0, 0);
                e->valueA4 = 0.0f;
            }
        }
        angle = -fn_800E9124(&e->transform.position, &e->target7B8);
        e->transform.rotation.x += fn_800E93E8(e->transform.rotation.x, angle, turnRate * dt);
        while (e->transform.rotation.x >= 3.1415927f) {
            e->transform.rotation.x -= 6.2831855f;
        }
        while (e->transform.rotation.x <= -3.1415927f) {
            e->transform.rotation.x += 6.2831855f;
        }
        break;
    }

    move.x = 0.0f;
    move.y = 0.0f;
    if (e->state95 == 0) {
        move.z = e->value7B4 * dt;
    } else {
        move.z = e->value7B4 * 3.0f * dt;
    }
    fn_800F89C4(matrix, e->transform.rotation);
    PSMTXMultVec(matrix, &move, &move);
    e->transform.position.x += move.x;
    e->transform.position.y += move.y;
    e->transform.position.z += move.z;

    if (e->value797 != 0) {
        e->value797 = 0;
        e->flags7A8 |= 0x10;
        e->state830 = 0;
        e->state95 = 1;
        e->timerAC = 0.0f;
        fn_800FE8C0(e, 1, 3);
    } else if (e->state95 == 0) {
        if (e->value796 == 0) {
            fn_800DD9A0(e, lbl_8021B048);
        } else {
            fn_800FE8C0(e, 3, 0);
        }
    } else if (e->state95 == 1) {
        if (e->state2C0 != 0) {
            e->value832 = 1;
            fn_800FE8C0(e, 3, 0);
        } else {
            fn_800FE970(player, e, 0, 0, 40.0f, 0x10020000, 0x14);
        }
    }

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
