#include "game.h"
#include "game_entity.h"

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

s32 fn_8019D630(void);
f32 fn_80032CF8(GameEntity *entity);
f32 fn_80033188(const GameVec3 *a, const GameVec3 *b);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
void fn_800AC454(GameEntity *entity);
void fn_800FE8C0(GameEntity *entity, s32 a, s32 b);

extern f32 lbl_8021E104[][4];
extern f32 lbl_8021E144[][4];

/* State handler, switched on 0x92: fades alpha277 in and out, moves in y to a height from
   lbl_8021E104 and in z to a position from lbl_8021E144, and turns to angle2EC. */
void fn_800AB2D0(GameEntity *e)
{
    f32 dt = lbl_803381B0->value52484;
    f32 limit;

    e->valueA4 += dt;
    switch (e->state92) {
    case 0:
        e->flags8C |= 0x10;
        e->flags8C &= ~0x9000;
        e->flags7A8 |= 0x10;
        e->object774->flagsD0 |= 0x1000;
        e->state92++;
    case 1:
        if (e->alpha277 > 0xFC) {
            e->alpha277 = 0xFF;
            e->flags8C &= ~0x10;
            e->flags8C |= 0x9000;
            e->flags7A8 &= ~0x10;
            e->object774->flagsD0 &= ~0x1000;
            e->valueA4 = 0.0f;
            e->state92++;
        } else {
            e->alpha277 += 3;
        }
        break;
    case 2:
        if (e->valueA4 > 20.0f) {
            fn_800AC454(e);
            e->valueA4 = 0.0f;
            e->state92++;
        }
        break;
    case 3:
        if (e->valueA4 > 20.0f) {
            fn_800AC454(e);
            e->valueA4 = 0.0f;
            e->state92++;
        }
        break;
    case 4:
        if (e->valueA4 > 90.0f) {
            if (e->index9C > 10) {
                e->flags8C |= 0x10;
                e->flags8C &= ~0x9000;
                e->flags7A8 |= 0x10;
                e->object774->flagsD0 |= 0x1000;
                e->state92 = 7;
            } else {
                e->angle7B0 = lbl_8021E104[e->flags9B6][fn_8019D630() & 3];
                e->offset268.y = e->transform.position.y - e->angle7B0 > 0.0f ? -25.0f : 25.0f;
                e->index9C++;
                e->state92++;
            }
        }
        break;
    case 5:
        e->transform.position.y += e->offset268.y * dt;
        if ((e->offset268.y < 0.0f && e->transform.position.y - e->angle7B0 < 0.0f) ||
            (e->offset268.y >= 0.0f && e->transform.position.y - e->angle7B0 > 0.0f)) {
            e->transform.position.y = e->angle7B0;
            e->valueA4 = 0.0f;
            if (e->index9B8 == 0) {
                if (ABS(e->transform.rotation.y) < 1.5707964f && fn_80032CF8(e) < 0.0f) {
                    e->state95 = 3;
                    e->angle2EC = 3.1415927f;
                } else if (ABS(e->transform.rotation.y) > 1.5707964f && fn_80032CF8(e) > 0.0f) {
                    e->state95 = 2;
                    e->angle2EC = 0.0f;
                } else {
                    e->angle2EC = e->transform.rotation.y;
                }
                e->state92 = 9;
            } else {
                if (e->state95 == 2) {
                    e->flags9B6 = e->flags9B6 != 3 ? e->flags9B6 + 1 : 0;
                    e->value7B4 = lbl_8021E144[0][e->flags9B6];
                    e->offset268.z = 20.0f;
                } else {
                    e->flags9B6 = e->flags9B6 != 0 ? e->flags9B6 - 1 : 3;
                    e->value7B4 = lbl_8021E144[1][e->flags9B6];
                    e->offset268.z = -20.0f;
                }
                e->transform.rotation.z = 0.0f;
                e->state92++;
            }
        }
        break;
    case 6:
        e->transform.position.z += e->offset268.z * dt;
        limit = ABS(e->offset268.z);
        if (ABS(fn_80033188(&e->transform.position, (GameVec3 *)&e->value7AC)) < limit) {
            e->transform.position.z = e->value7B4;
            e->valueA4 = 0.0f;
            e->angle7B0 = lbl_8021E104[e->flags9B6][fn_8019D630() & 3];
            e->offset268.y = e->transform.position.y - e->angle7B0 > 0.0f ? -20.0f : 20.0f;
            e->state92 = 5;
        }
        break;
    case 7:
        if (e->alpha277 <= 6) {
            e->alpha277 = 0;
            fn_800FE8C0(e, 3, 0);
        } else {
            e->alpha277 -= 7;
        }
        break;
    case 8:
        e->flags7A8 &= ~1;
        e->transform.position.x -= dt * 10.0f;
        e->transform.rotation.y += dt * 0.08726646f;
        while (e->transform.rotation.y >= 3.1415927f) {
            e->transform.rotation.y -= 6.2831855f;
        }
        while (e->transform.rotation.y <= -3.1415927f) {
            e->transform.rotation.y += 6.2831855f;
        }
        if (e->alpha277 <= 6) {
            e->alpha277 = 0;
            fn_800FE8C0(e, 3, 0);
        } else {
            e->alpha277 -= 7;
        }
        break;
    case 9:
        if (e->transform.rotation.y - e->angle2EC < dt * 0.20943952f) {
            e->transform.rotation.y = e->angle2EC;
            e->valueA4 = 0.0f;
            e->state92 = 1;
        } else {
            e->transform.rotation.y += fn_800E93E8(e->transform.rotation.y, e->angle2EC, dt * 0.20943952f);
            while (e->transform.rotation.y >= 3.1415927f) {
                e->transform.rotation.y -= 6.2831855f;
            }
            while (e->transform.rotation.y <= -3.1415927f) {
                e->transform.rotation.y += 6.2831855f;
            }
        }
        break;
    }
}
