#include "game.h"
#include "game_entity.h"

typedef f32 Mtx34[3][4];

extern GameEntity lbl_802C6280;
extern void (*lbl_8021EB84[])(GameEntity *);

s32 fn_8019D630(void);
f32 fn_8019D704(void);
int fn_80129E1C(GameEntity *entity, int sound, int b);
s32 fn_80129D10(s32, s32);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
f32 fn_800E9124(GameVec3 *, GameVec3 *);
void fn_800FE808(GameEntity *entity, f32 speed, f32 angle);
void fn_800FE8D8(GameEntity *entity, int a, int b, int c, int d);
void fn_800FE8C0(GameEntity *entity, int a, int b);
GameEntity *fn_8009F3C4(int a, int type, int b, int c, int d, int e, f32 rotationY, f32 x, f32 y, f32 z, u8 f,
                        u8 group);
GameEntity *fn_8009F4E8(s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, u8, u8);
GameWorldObject *fn_800C503C(s32, s32, s32, s32);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
void fn_800C52FC(GameWorldObject *, u32, s32, s32, s32, f32, f32, f32, f32);
void fn_800F89C4(Mtx34 m, GameVec3 rotation);
void fn_8019BF80(s32);
void fn_800A1198(GameEntity *);
void PSMTXMultVec(Mtx34 m, GameVec3 *src, GameVec3 *dst);
void PSVECScale(GameVec3 *src, GameVec3 *dst, f32 scale);
f32 sinf(f32);
void fn_800BA6A8(GameEntity *entity, Mtx34 mtx, GameVec3 *muzzle, GameVec3 *aim);

#define DIFFICULTY ((s8)lbl_803381B0->resetArea[0xF1 - 0xE0])

void fn_800B93E4(GameEntity *e)
{
    GameEntity *player = &lbl_802C6280;
    f32 dt = lbl_803381B0->value52484;

    switch (e->state92) {
    case 0:
        if (fn_8019D630() & 1) {
            fn_80129E1C(e, 5, 0);
        } else {
            fn_80129E1C(e, 6, 0);
        }
        if (e->transform.position.z < player->transform.position.z) {
            e->value7B4 = player->transform.position.z + 430.00003f;
            e->angle2EC = 3.1415927f;
            e->state92 = 1;
        } else {
            e->value7B4 = player->transform.position.z - 430.00003f;
            e->angle2EC = 0.0f;
            e->state92 = 2;
        }
        e->state93 = 0;
        e->valueA8 = 14.0f;
        if (DIFFICULTY > 1) {
            e->valueA8 *= 2.0f;
        }
        break;
    case 1:
        if (e->state93 == 0) {
            if (e->transform.rotation.y > 1.5707964f &&
                e->transform.position.z <= player->transform.position.z - 430.00003f) {
                e->angle2EC = e->transform.rotation.y < 1.5707964f ? 3.1415927f : 0.0f;
                if (fn_8019D630() & 1) {
                    fn_80129E1C(e, 0, 0);
                } else {
                    fn_80129E1C(e, 1, 0);
                }
                e->state93 = 1;
            } else if (e->transform.position.z >= player->transform.position.z + 430.00003f) {
                e->angle2EC = e->transform.rotation.y < 1.5707964f ? 3.1415927f : 0.0f;
                if (fn_8019D630() & 1) {
                    fn_80129E1C(e, 0, 0);
                } else {
                    fn_80129E1C(e, 1, 0);
                }
                e->state92 = 3;
            } else {
                fn_800FE808(e, e->valueA8 * dt, e->transform.rotation.y);
            }
        } else {
            f32 step = fn_800E93E8(e->transform.rotation.y, e->angle2EC, dt * 0.05235988f);
            e->transform.rotation.y += step;
            while (e->transform.rotation.y >= 3.1415927f) {
                e->transform.rotation.y -= 6.2831855f;
            }
            while (e->transform.rotation.y <= -3.1415927f) {
                e->transform.rotation.y += 6.2831855f;
            }
            if (step <= 0.0f) {
                fn_800FE8D8(e, 1, 3, 4, 0);
            }
        }
        break;
    case 2:
        if (e->state93 == 0) {
            if (e->transform.rotation.y < 1.5707964f &&
                e->transform.position.z >= player->transform.position.z + 430.00003f) {
                e->angle2EC = e->transform.rotation.y < 1.5707964f ? 3.1415927f : 0.0f;
                if (fn_8019D630() & 1) {
                    fn_80129E1C(e, 0, 0);
                } else {
                    fn_80129E1C(e, 1, 0);
                }
                e->state93 = 1;
            } else if (e->transform.position.z <= player->transform.position.z - 430.00003f) {
                e->angle2EC = e->transform.rotation.y < 1.5707964f ? 3.1415927f : 0.0f;
                if (fn_8019D630() & 1) {
                    fn_80129E1C(e, 0, 0);
                } else {
                    fn_80129E1C(e, 1, 0);
                }
                e->state92 = 3;
            } else {
                fn_800FE808(e, e->valueA8 * dt, e->transform.rotation.y);
            }
        } else {
            f32 step = fn_800E93E8(e->transform.rotation.y, e->angle2EC, dt * 0.05235988f);
            e->transform.rotation.y += step;
            while (e->transform.rotation.y >= 3.1415927f) {
                e->transform.rotation.y -= 6.2831855f;
            }
            while (e->transform.rotation.y <= -3.1415927f) {
                e->transform.rotation.y += 6.2831855f;
            }
            if (step <= 0.0f) {
                fn_800FE8D8(e, 1, 3, 4, 0);
            }
        }
        break;
    case 3: {
        f32 step = fn_800E93E8(e->transform.rotation.y, e->angle2EC, dt * 0.05235988f);
        e->transform.rotation.y += step;
        while (e->transform.rotation.y >= 3.1415927f) {
            e->transform.rotation.y -= 6.2831855f;
        }
        while (e->transform.rotation.y <= -3.1415927f) {
            e->transform.rotation.y += 6.2831855f;
        }
        if (step <= 0.0f) {
            e->state93 = e->flag7D0 & 1;
            e->flag7D0++;
            e->state92++;
        }
        break;
    }
    case 4: {
        e->angle7B0 += dt * 0.02f;
        while (e->angle7B0 >= 3.1415927f) {
            e->angle7B0 -= 6.2831855f;
        }
        while (e->angle7B0 <= -3.1415927f) {
            e->angle7B0 += 6.2831855f;
        }
        e->transform.position.y += sinf(e->angle7B0) * 0.8f * dt;
        if (e->state93 != 0) {
            e->transform.position.y += dt * 12.0f;
            if (e->transform.position.y >= e->referenceY + 400.0f + 1050.0f) {
                goto arrived;
            }
        } else {
            e->transform.position.y -= dt * 12.0f;
            if (e->transform.position.y <= e->referenceY + 400.0f - 40.0f) {
                goto arrived;
            }
        }
        break;
    arrived: /* both arms jump here; a flag variable is not threaded by this compiler (li/cmpwi remain) */
        {
            if (DIFFICULTY > 1) {
                GameEntity *shot;

                fn_80129E1C(e, 0xB, 0);
                shot = fn_8009F3C4(-1, 0x96B007, 0x54, 0, 0xFF, 0x202, e->transform.rotation.y,
                                   e->transform.position.x - 120.00001f, e->transform.position.y - 40.0f,
                                   e->transform.position.z, e->value831, e->group794);
                if (shot != NULL) {
                    shot->flags7A8 &= ~1;
                    /* 0x78, 0x7C, 0x80 look like a scale vector: z = y = x = 0.3 (the chain sets the store order) */
                    shot->scale80 = shot->value7C = shot->value78 = 0.3f;
                    shot->angle7B0 = 3.0f;
                    shot->value7B4 = 0.1f;
                    shot->value7C4 = 2.0f;
                    shot->transform.rotation.x = -0.05f;
                    shot->referenceY = e->referenceY;
                    fn_800FE8D8(shot, 1, 1, 2, 0);
                }
                shot = fn_8009F3C4(-1, 0x96B007, 0x54, 0, 0xFF, 0x202, e->transform.rotation.y,
                                   e->transform.position.x + 120.00001f, e->transform.position.y - 40.0f,
                                   e->transform.position.z, e->value831, e->group794);
                if (shot != NULL) {
                    shot->flags7A8 &= ~1;
                    /* 0x78, 0x7C, 0x80 look like a scale vector: z = y = x = 0.3 (the chain sets the store order) */
                    shot->scale80 = shot->value7C = shot->value78 = 0.3f;
                    shot->angle7B0 = 3.0f;
                    shot->value7B4 = 0.01f;
                    shot->value7C4 = 2.0f;
                    shot->transform.rotation.x = -0.05f;
                    shot->referenceY = e->referenceY;
                    fn_800FE8D8(shot, 1, 1, 2, 0);
                }
            }
            e->state92++;
        }
        break;
    }
    case 5:
        if (e->state93 != 0) {
            e->transform.position.y -= dt * 4.0f;
            if (e->transform.position.y <= e->referenceY + 400.0f - 40.0f) {
                e->transform.position.y = e->referenceY + 400.0f - 40.0f;
                fn_800FE8C0(e, 1, 0);
            }
        } else {
            e->transform.position.y += dt * 4.0f;
            if (e->transform.position.y >= e->referenceY + 400.0f + 1050.0f) {
                e->transform.position.y = e->referenceY + 400.0f + 1050.0f;
                fn_800FE8C0(e, 1, 0);
            }
        }
        e->valueA4 += dt;
        if (e->valueA4 > 12.0f) {
            GameVec3 muzzle;
            GameVec3 aim;
            Mtx34 m;

            fn_800F89C4(m, e->transform.rotation);
            if ((lbl_803381B0->flagsAA4 & 0x40000000) && lbl_803381B0->value52453 != 0) {
                fn_80129E1C(e, 4, 0);
            } else {
                fn_80129E1C(e, 3, 0);
            }
            if (e->transform.rotation.y < 1.5707964f) {
                muzzle.x = -26.0f;
            } else {
                muzzle.x = 26.0f;
            }
            muzzle.y = -54.0f;
            muzzle.z = 142.0f;
            aim.x = muzzle.x;
            aim.y = muzzle.y;
            aim.z = muzzle.z + 100.0f;
            fn_800BA6A8(e, m, &muzzle, &aim);
            e->valueA4 = 0.0f;
        }
        break;
    }
}

/* State machine on state92, a close relative of fn_800B93E4: turns and moves relative to lbl_802C6280, approaches
   that entity's referenceY + 600 in y, then creates two entities 120 to either side of its own x, twice over
   (ten times when DIFFICULTY is above 1). */
void fn_800B9DBC(GameEntity *e)
{
    GameEntity *player = &lbl_802C6280;
    f32 dt = lbl_803381B0->value52484;

    switch (e->state92) {
    case 0:
        if (fn_8019D630() & 1) {
            fn_80129E1C(e, 5, 0);
        } else {
            fn_80129E1C(e, 6, 0);
        }
        if (e->transform.position.z < player->transform.position.z) {
            e->value7B4 = player->transform.position.z + 430.00003f;
            e->angle2EC = 3.1415927f;
            e->state92 = 1;
        } else {
            e->value7B4 = player->transform.position.z - 430.00003f;
            e->angle2EC = 0.0f;
            e->state92 = 2;
        }
        e->state93 = 0;
        e->valueA8 = 14.0f;
        if (DIFFICULTY > 1) {
            e->valueA8 *= 2.0f;
        }
        break;
    case 1:
        if (e->state93 == 0) {
            if (e->transform.rotation.y > 1.5707964f &&
                e->transform.position.z <= player->transform.position.z - 430.00003f) {
                e->angle2EC = e->transform.rotation.y < 1.5707964f ? 3.1415927f : 0.0f;
                if (fn_8019D630() & 1) {
                    fn_80129E1C(e, 0, 0);
                } else {
                    fn_80129E1C(e, 1, 0);
                }
                e->state93 = 1;
            } else if (e->transform.position.z >= player->transform.position.z + 430.00003f) {
                e->angle2EC = e->transform.rotation.y < 1.5707964f ? 3.1415927f : 0.0f;
                if (fn_8019D630() & 1) {
                    fn_80129E1C(e, 0, 0);
                } else {
                    fn_80129E1C(e, 1, 0);
                }
                e->state92 = 3;
            } else {
                fn_800FE808(e, e->valueA8 * dt, e->transform.rotation.y);
            }
        } else {
            f32 step = fn_800E93E8(e->transform.rotation.y, e->angle2EC, dt * 0.05235988f);
            e->transform.rotation.y += step;
            while (e->transform.rotation.y >= 3.1415927f) {
                e->transform.rotation.y -= 6.2831855f;
            }
            while (e->transform.rotation.y <= -3.1415927f) {
                e->transform.rotation.y += 6.2831855f;
            }
            if (step <= 0.0f) {
                fn_800FE8D8(e, 1, 2, 4, 0);
            }
        }
        break;
    case 2:
        if (e->state93 == 0) {
            if (e->transform.rotation.y < 1.5707964f &&
                e->transform.position.z >= player->transform.position.z + 430.00003f) {
                e->angle2EC = e->transform.rotation.y < 1.5707964f ? 3.1415927f : 0.0f;
                if (fn_8019D630() & 1) {
                    fn_80129E1C(e, 0, 0);
                } else {
                    fn_80129E1C(e, 1, 0);
                }
                e->state93 = 1;
            } else if (e->transform.position.z <= player->transform.position.z - 430.00003f) {
                e->angle2EC = e->transform.rotation.y < 1.5707964f ? 3.1415927f : 0.0f;
                if (fn_8019D630() & 1) {
                    fn_80129E1C(e, 0, 0);
                } else {
                    fn_80129E1C(e, 1, 0);
                }
                e->state92 = 3;
            } else {
                fn_800FE808(e, e->valueA8 * dt, e->transform.rotation.y);
            }
        } else {
            f32 step = fn_800E93E8(e->transform.rotation.y, e->angle2EC, dt * 0.05235988f);
            e->transform.rotation.y += step;
            while (e->transform.rotation.y >= 3.1415927f) {
                e->transform.rotation.y -= 6.2831855f;
            }
            while (e->transform.rotation.y <= -3.1415927f) {
                e->transform.rotation.y += 6.2831855f;
            }
            if (step <= 0.0f) {
                fn_800FE8D8(e, 1, 2, 4, 0);
            }
        }
        break;
    case 3: {
        f32 step = fn_800E93E8(e->transform.rotation.y, e->angle2EC, dt * 0.05235988f);
        e->transform.rotation.y += step;
        while (e->transform.rotation.y >= 3.1415927f) {
            e->transform.rotation.y -= 6.2831855f;
        }
        while (e->transform.rotation.y <= -3.1415927f) {
            e->transform.rotation.y += 6.2831855f;
        }
        if (step <= 0.0f) {
            e->state92++;
        }
        if (player->referenceY + 600.0f > e->transform.position.y) {
            e->transform.position.y += 4.0f;
            if (player->referenceY + 600.0f <= e->transform.position.y) {
                e->transform.position.y = player->referenceY + 600.0f;
            }
        } else if (player->referenceY + 600.0f < e->transform.position.y) {
            e->transform.position.y -= 4.0f;
            if (player->referenceY + 600.0f >= e->transform.position.y) {
                e->transform.position.y = player->referenceY + 600.0f;
            }
        }
        break;
    }
    case 4:
        if (player->referenceY + 600.0f > e->transform.position.y) {
            e->transform.position.y += 4.0f;
            if (player->referenceY + 600.0f <= e->transform.position.y) {
                e->transform.position.y = player->referenceY + 600.0f;
                e->state92++;
            }
        } else if (player->referenceY + 600.0f < e->transform.position.y) {
            e->transform.position.y -= 4.0f;
            if (player->referenceY + 600.0f >= e->transform.position.y) {
                e->transform.position.y = player->referenceY + 600.0f;
                e->state92++;
            }
        } else {
            e->state92++;
        }
        break;
    case 5: {
        GameEntity *shot;

        fn_80129E1C(e, 0xB, 0);
        shot = fn_8009F3C4(-1, 0x96B007, 0x54, 0, 0xFF, 0x202, e->transform.rotation.y,
                           e->transform.position.x - 120.00001f, e->transform.position.y - 40.0f,
                           e->transform.position.z, e->value831, e->group794);
        if (shot != NULL) {
            shot->flags7A8 &= ~1;
            /* the chain sets the store order */
            shot->scale80 = shot->value7C = shot->value78 = 0.3f;
            shot->angle7B0 = 3.0f;
            shot->value7B4 = 0.1f;
            shot->value7C4 = 2.0f;
            shot->transform.rotation.x = -0.05f;
            shot->referenceY = e->referenceY;
            fn_800FE8D8(shot, 1, 1, 2, 0);
        }
        shot = fn_8009F3C4(-1, 0x96B007, 0x54, 0, 0xFF, 0x202, e->transform.rotation.y,
                           e->transform.position.x + 120.00001f, e->transform.position.y - 40.0f,
                           e->transform.position.z, e->value831, e->group794);
        if (shot != NULL) {
            shot->flags7A8 &= ~1;
            /* the chain sets the store order */
            shot->scale80 = shot->value7C = shot->value78 = 0.3f;
            shot->angle7B0 = 3.0f;
            shot->value7B4 = 0.01f;
            shot->value7C4 = 2.0f;
            shot->transform.rotation.x = -0.05f;
            shot->referenceY = e->referenceY;
            fn_800FE8D8(shot, 1, 1, 2, 0);
        }
        e->valueA4 = 0.0f;
        e->state92++;
    }
        /* fallthrough */
    case 6:
        e->valueA4 += dt;
        if (DIFFICULTY > 1) {
            if (e->valueA4 > 60.0f) {
                e->state93++;
                if (e->state93 > 9) {
                    e->state92++;
                } else {
                    e->state92 = 4;
                }
            }
        } else {
            if (e->valueA4 > 120.0f) {
                e->state93++;
                if (e->state93 > 1) {
                    e->state92++;
                } else {
                    e->state92 = 4;
                }
            }
        }
        break;
    case 7:
        e->valueA4 += dt;
        if (e->valueA4 > 120.0f) {
            fn_800FE8C0(e, 1, 0);
        }
        break;
    }
}

void fn_800BA65C(GameEntity *e)
{
    switch (e->state92) {
    case 0:
        e->state92++;
        /* fallthrough */
    case 1:
        fn_800FE8C0(e, 1, 0);
        break;
    }
}

void fn_800BA6A8(GameEntity *entity, Mtx34 mtx, GameVec3 *muzzle, GameVec3 *aim)
{
    GameVec3 offset;
    GameEntity *shot;

    PSMTXMultVec(mtx, muzzle, &offset);
    PSVECScale(&offset, &offset, entity->scale80);
    if ((lbl_803381B0->flagsAA4 & 0x40000000) && lbl_803381B0->value52453 != 0) {
        shot = fn_8009F4E8(-1, 0x162017, 0x2D, 0, 0xFF, 0x202, 0.0f,
                           entity->transform.position.x + offset.x, entity->transform.position.y + offset.y,
                           entity->transform.position.z + offset.z, entity->value831, entity->group794);
    } else {
        shot = fn_8009F4E8(-1, 0x162013, 0x2D, 0, 0xFF, 0x202, 0.0f,
                           entity->transform.position.x + offset.x, entity->transform.position.y + offset.y,
                           entity->transform.position.z + offset.z, entity->value831, entity->group794);
    }
    if (shot != NULL) {
        shot->flags7A8 &= ~1;
        PSMTXMultVec(mtx, aim, &offset);
        PSVECScale(&offset, &offset, entity->scale80);
        offset.x += entity->transform.position.x;
        offset.y += entity->transform.position.y;
        offset.z += entity->transform.position.z;
        shot->owner7A4 = entity;
        shot->transform.rotation.x = -fn_800E9124(&shot->transform.position, &offset);
        shot->transform.rotation.y = 0.0f;
        shot->transform.rotation.z = 0.0f;
        shot->referenceY = -32000.0f;
    }
}

void fn_800BA834(GameEntity *e)
{
    fn_800FE8C0(e, 1, 0);
}

void fn_800BA85C(GameEntity *entity)
{
    lbl_8021EB84[entity->state91](entity);
}

/* State machine on state92: state 0 creates nine pairs of objects and falls into state 1, which turns toward
   angle2EC and moves down until position.y reaches referenceY; state 2 creates one more object and calls
   fn_800A1198. */
void fn_800BA894(GameEntity *e)
{
    GameVec3 position;
    GameWorldObject *object;
    u32 i;
    f32 dt = lbl_803381B0->value52484;

    switch (e->state92) {
    case 0:
        fn_80129E1C(e, 7, 0);
        position = e->vector19C;
        position.y += 100.0f;
        object = fn_800C513C(0x126, 0, &position);
        if (object != NULL) {
            fn_800C52FC(object, 0x8000, 0xFD, 8, 2, 1.0f, 5.0f, 0.0f, 0.0f);
            object->value238 = 120.0f;
        }
        e->flags7A8 |= 0x10;
        if (e->transform.rotation.y < 1.5707964f) {
            e->angle2EC = 0.0f;
        } else {
            e->angle2EC = 3.1415927f;
        }
        e->valueA4 = 0.0f;
        e->valueA8 = 10.0f;
        if (DIFFICULTY > 1) {
            e->valueA8 *= 2.0f;
        }
        for (i = 0; i < 9; i++) {
            object = fn_800C503C(0x105, 0, e->value84, i);
            if (object != NULL) {
                object->position90.z = 2.0f;
                object->value238 = 110.0f;
                object->flagsD0 |= 0x2000;
                if (e->transform.rotation.y < 1.5707964f) {
                    object->flagsD0 |= 4;
                }
                object->valueD4 = -1;
            }
            e->links834[i] = (GameEntity *)object;
            object = fn_800C503C(0x823C, 1, e->value84, 0);
            if (object != NULL) {
                object->vector58.y = 2.0f;
                object->value9C = 0.03f;
                object->flagsD0 |= 0x2000;
                if (e->transform.rotation.x < 0.0f) {
                    if (e->transform.rotation.x < -1.5707964f) {
                        object->flagsD0 |= 4;
                    }
                } else if (e->transform.rotation.x > 1.5707964f) {
                    object->flagsD0 |= 4;
                }
            }
        }
        e->state93 = 0;
        e->state92++;
        /* fallthrough */
    case 1:
        e->transform.rotation.y += fn_800E93E8(e->transform.rotation.y, e->angle2EC, dt * 0.10471976f);
        while (e->transform.rotation.y >= 3.1415927f) {
            e->transform.rotation.y -= 6.2831855f;
        }
        while (e->transform.rotation.y <= -3.1415927f) {
            e->transform.rotation.y += 6.2831855f;
        }
        e->transform.position.y -= dt * 4.0f;
        if (e->transform.position.y <= e->referenceY) {
            e->state92++;
        }
        fn_800FE808(e, e->valueA8 * dt, e->transform.rotation.y);
        e->transform.rotation.z += dt * 0.02f;
        if (e->transform.rotation.z >= 0.7853982f) {
            e->transform.rotation.z = 0.7853982f;
        }
        e->valueA4 += dt;
        if (e->valueA4 >= 5.0f) {
            position = e->vector19C;
            position.y += fn_8019D704() * 100.0f;
            position.z += fn_8019D704() * 200.0f;
            object = fn_800C513C(0x126, 0, &position);
            if (object != NULL) {
                fn_800C52FC(object, 0x8000, 0xFD, 8, 2, 1.0f, (fn_8019D630() & 1) + 1, 0.0f, 0.0f);
                object->value238 = 110.0f;
            }
            e->valueA4 = 0.0f;
        }
        break;
    case 2:
        position = e->vector19C;
        position.y += 100.0f;
        object = fn_800C513C(0x126, 0, &position);
        if (object != NULL) {
            fn_800C52FC(object, 0x8000, 0xFD, 8, 2, 1.0f, 9.0f, 0.0f, 0.0f);
            object->value238 = 90.0f;
        }
        fn_80129D10(0, 0x71);
        e->flags8C &= ~0x9000;
        e->flags7A8 |= 0x80000000;
        fn_8019BF80(10);
        fn_800A1198(e);
        break;
    }
}
