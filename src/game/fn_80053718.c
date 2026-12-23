#include "game.h"

int fn_800E348C(GameEntity *, int, int, int, int);
int fn_800E36CC(GameEntity *);
f32 fn_800E93E8(f32, f32, f32);
f32 cosf(f32);
void fn_800FE808(GameEntity *, f32, f32);
GameEntity *fn_8019D610(u32, s32);
u32 fn_8019D630(void);
f32 fn_800E90A4(const GameVec3 *, const GameVec3 *);
void fn_800FE8C0(GameEntity *, s32, s32);
int fn_80129E1C(GameEntity *, int, int);

/* Steps by state92: 0 sets valueA4; 1 counts it down, starting it again when it runs out, until the squared distance
   to the player's position plus the vector at 0x60 of the object fn_8019D610(player->value84, 1) returns is at most
   72900; 2 and 3 move y by value7EC, which falls by step * 0.45. */
void fn_80053718(GameEntity *e) {
    GameVec3 target;
    GameEntity *player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;
    GameEntity *node;

    switch (e->state92) {
    case 0:
        fn_800E348C(e, 0, 0, 0, 6);
        e->valueA4 = e->flags98 * 300 + (int)(fn_8019D630() & 0x3F);
        e->state92++;
    case 1:
        e->valueA4 -= step;
        if (e->valueA4 <= 0.0f) {
            fn_80129E1C(e, 0, 0);
            e->valueA4 = e->flags98 * 300 + (int)(fn_8019D630() & 0x3F);
        }
        node = fn_8019D610(player->value84, 1);
        target.x = node->transform.position.x + player->transform.position.x;
        target.y = node->transform.position.y + player->transform.position.y;
        target.z = node->transform.position.z + player->transform.position.z;
        if (fn_800E90A4(&e->transform.position, &target) <= 72900.0f) {
            e->value7EC = 1.8f;
            e->state92++;
        }
        break;
    case 2:
        e->value7EC -= step * 0.45f;
        e->transform.position.y += e->value7EC * step;
        if (e->value7EC < -4.0f) {
            fn_800E348C(e, 2, 0, 0, 0x10);
            e->state92++;
        }
        break;
    case 3:
        e->value7EC -= step * 0.45f;
        e->transform.position.y += e->value7EC * step;
        if (fn_800E36CC(e) != 0) {
            fn_800FE8C0(e, 1, 1);
        }
        return;
    }
    fn_800E36CC(e);
}

/* Steps by state92: 0 sets the timers, the yaw and a target z beside the player; 1 picks a new target z and yaw;
   2 moves y to a height above the player; 3 turns to angle2EC and moves forward, going back to 1 once the target z
   is passed. When valueA4 has run down, a random bit decides between fn_800FE8C0 and a new valueA4. */
void fn_80053980(GameEntity *e) {
    GameEntity *player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;

    switch (e->state92) {
    case 0:
        fn_800E348C(e, 1, 0, 0x80000011, 3);
        if (e->flags98 & 1) {
            e->target7B8.z = player->transform.position.z - 120.00001f + e->flags98 * 10;
            e->transform.rotation.y = e->angle2EC = 3.1415927f;
        } else {
            e->target7B8.z = player->transform.position.z + 120.00001f - e->flags98 * 10;
            e->transform.rotation.y = e->angle2EC = 0.0f;
        }
        e->angle7B0 = e->flags98 * 3 + 1.5707964f;
        if (e->state95 == 1) {
            e->valueA4 = (e->flags98 & 0xF) * 6 + 180;
            e->valueA4 *= 0.5f;
        } else {
            e->valueA4 = 180 - e->flags98 * 7;
        }
        if (e->state93 != 0) {
            e->valueA4 *= 0.5f;
        }
        e->valueA8 = 0.0f;
        e->state92 = 2;
        break;
    case 1:
        if (player->transform.position.z >= e->transform.position.z) {
            e->target7B8.z = player->transform.position.z + 120.00001f + e->flags98 * 3;
            e->angle2EC = 0.0f;
        } else {
            e->target7B8.z = player->transform.position.z - 120.00001f - e->flags98 * 3;
            e->angle2EC = 3.1415927f;
        }
        e->state92++;
    case 2:
        e->target7B8.y = player->transform.position.y + 209.99998f + e->flags98 * 2;
        if (e->transform.position.y < e->target7B8.y) {
            e->transform.position.y += step * 6.0f;
            if (e->transform.position.y > e->target7B8.y) {
                e->transform.position.y = e->target7B8.y;
                e->state92++;
            }
        } else if (e->transform.position.y > e->target7B8.y) {
            e->transform.position.y -= step * 2.0f;
            if (e->transform.position.y < e->target7B8.y) {
                e->transform.position.y = e->target7B8.y;
                e->state92++;
            }
        }
    case 3:
        e->transform.rotation.y += fn_800E93E8(e->transform.rotation.y, e->angle2EC, step * 0.06981317f);
        while (e->transform.rotation.y >= 3.1415927f) {
            e->transform.rotation.y -= 6.2831855f;
        }
        while (e->transform.rotation.y <= -3.1415927f) {
            e->transform.rotation.y += 6.2831855f;
        }
        if (e->angle2EC >= 1.5707964f) {
            if (e->target7B8.z > e->transform.position.z) {
                e->state92 = 1;
            }
        } else {
            if (e->target7B8.z < e->transform.position.z) {
                e->state92 = 1;
            }
        }
        e->transform.position.y += cosf(e->angle7B0) * 6.0f * step;
        e->angle7B0 += step * 0.1f;
        fn_800FE808(e, step * 8.0f, e->transform.rotation.y);
        e->valueA4 -= step;
        if (e->valueA4 <= 0.0f) {
            if (fn_8019D630() & 1) {
                if (e->state95 == 1 && lbl_803381B0->value52470 != 0) {
                    lbl_803381B0->value52470--;
                    fn_800FE8C0(e, 1, 4);
                } else {
                    fn_800FE8C0(e, 1, 4);
                }
            } else {
                e->valueA4 = 180 - e->flags98 * 3;
            }
        } else if (e->flags174 & 0x20) {
            if (e->valueA8 <= 0.0f) {
                if (e->angle2EC >= 1.5707964f) {
                    e->angle2EC = 0.0f;
                } else {
                    e->angle2EC = 3.1415927f;
                }
                e->state92 = 2;
                e->valueA8 = 60.0f;
            }
        } else {
            e->valueA8 -= step;
        }
        if ((lbl_803381B0->flagsAAC & 0x40000000) && e->state95 == 1) {
            fn_800FE8C0(e, 1, 3);
        }
        break;
    }
    if (fn_800E36CC(e) != 0) {
        fn_80129E1C(e, 1, 0);
    }
}
