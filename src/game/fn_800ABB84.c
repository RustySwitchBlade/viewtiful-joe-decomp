#include "game.h"
#include "game_entity.h"

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

f32 fn_80032CF8(GameEntity *entity);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
void fn_800AC454(GameEntity *entity);
void fn_800FE8C0(GameEntity *entity, s32 a, s32 b);
s32 fn_80129E1C(GameEntity *entity, s32 sound, s32 b);

/* State handler, switched on 0x92: fades alpha277 in, then nine times calls fn_800AC454, picks
   angle2EC and turns to it, moving in y before each call but the first; last fades alpha277 out. */
void fn_800ABB84(GameEntity *e)
{
    f32 dt = lbl_803381B0->value52484;

    e->valueA4 += dt;
    switch (e->state92) {
    case 0:
        e->flags8C |= 0x10;
        e->flags8C &= ~0x9000;
        e->flags7A8 |= 0x10;
        e->object774->flagsD0 |= 0x1000;
        fn_80129E1C(e, 4, 0);
        e->state92++;
    case 1:
        if (e->alpha277 > 0xFC) {
            e->alpha277 = 0xFF;
            e->flags8C &= ~0x10;
            e->flags8C |= 0x9000;
            e->flags7A8 &= ~0x10;
            e->object774->flagsD0 &= ~0x1000;
            e->valueA4 = 0.0f;
            e->offset268.y = -4.0f;
            e->state92++;
        } else {
            e->alpha277 += 3;
        }
        break;
    case 5:
    case 8:
    case 11:
    case 14:
    case 17:
    case 20:
    case 23:
    case 26:
        e->transform.position.y -= e->offset268.y * dt;
    case 2:
        if (e->valueA4 > 20.0f) {
            fn_800AC454(e);
            e->valueA4 = 0.0f;
            e->state92++;
        }
        break;
    case 3:
    case 6:
    case 9:
    case 12:
    case 15:
    case 18:
    case 21:
    case 24:
    case 27:
        if (e->valueA4 > 10.0f) {
            if (ABS(e->transform.rotation.y) < 1.5707964f && fn_80032CF8(e) < 0.0f) {
                e->angle2EC = 3.1415927f;
            } else if (ABS(e->transform.rotation.y) > 1.5707964f && fn_80032CF8(e) > 0.0f) {
                e->angle2EC = 0.0f;
            } else {
                e->angle2EC = e->transform.rotation.y;
            }
            e->state92++;
        }
        break;
    case 4:
    case 7:
    case 10:
    case 13:
    case 16:
    case 19:
    case 22:
    case 25:
    case 28:
        if (e->transform.rotation.y - e->angle2EC < dt * 0.20943952f) {
            e->transform.rotation.y = e->angle2EC;
            e->valueA4 = 0.0f;
            e->state92++;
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
    case 29:
        e->flags8C |= 0x10;
        e->flags8C &= ~0x9000;
        e->flags7A8 |= 0x10;
        e->object774->flagsD0 |= 0x1000;
        e->state92++;
        break;
    case 30:
        if (e->alpha277 <= 6) {
            e->alpha277 = 0;
            fn_800FE8C0(e, 3, 0);
        } else {
            e->alpha277 -= 7;
        }
        break;
    }
}
