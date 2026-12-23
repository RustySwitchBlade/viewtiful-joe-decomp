#include "game.h"

#define PI 3.1415927f
#define TAU 6.2831855f
#define WRAP(a) while ((a) >= PI) (a) -= TAU; while ((a) <= -PI) (a) += TAU

u32 fn_8019D630(void);
f32 fn_8019D6A4(void);
int fn_800E348C(GameEntity *, int, int, int, int);
int fn_800E36CC(GameEntity *);
f32 fn_800E93E8(f32, f32, f32);
void fn_800FE808(GameEntity *, f32, f32);
void fn_800FE8C0(GameEntity *, int, int);

/* 5 + flags98 + a random number from 0 to mask */
static inline s32 random_count(GameEntity *e, s32 mask) {
    s32 random = fn_8019D630() & mask;
    s32 base = e->flags98 + 5;

    return random + base;
}

/* Turns to angle PI or 0, by which side of the player in z it is on, while moving forward and drifting
   towards 300 above the player; at random intervals it moves straight on at a random speed instead.
   rotation.x returns to 0 in every state. Changes state when value7CC or valueA4 runs out, or while flag
   0x80 of flags174 is clear */
void fn_8005E26C(GameEntity *e) {
    GameEntity *player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;

    switch (e->state92) {
    case 0:
        fn_800E348C(e, 0, 0, 1, 6);
        e->valueA4 = (f32)random_count(e, 15) * 10.0f + 480.0f;
        e->valueA4 /= 3.0f;
        e->valueA8 = (f32)random_count(e, 15) * 2.0f;
        e->valueA8 *= 0.5f;
        e->state92++;
    case 1:
        if (e->transform.position.z >= player->transform.position.z) {
            e->angle2EC = PI;
        } else {
            e->angle2EC = 0.0f;
        }
        e->state92++;
    case 2:
        e->transform.rotation.y += fn_800E93E8(e->transform.rotation.y, e->angle2EC, 0.13962634f);
        WRAP(e->transform.rotation.y);
        fn_800FE808(e, step * 4.0f, e->transform.rotation.y);
        if (e->flags174 & 0x20) {
            e->transform.position.y += 6.0f;
        }
        if (player->transform.position.y + 300.0f > e->transform.position.y) {
            e->transform.position.y += fn_8019D6A4() * 1.5f;
            if (player->transform.position.y > e->transform.position.y) {
                e->transform.position.y += 1.5f;
            }
        } else {
            e->transform.position.y -= fn_8019D6A4() * 1.5f;
            if (player->transform.position.y < e->transform.position.y) {
                e->transform.position.y -= 1.5f;
            }
        }
        e->valueA8 -= step;
        if (e->valueA8 <= 0.0f) {
            e->valueA8 = (f32)random_count(e, 7) * 2.0f;
            e->valueA8 *= 0.5f;
            e->value7B4 = (f32)(s32)(fn_8019D630() & 7) + 4.0f;
            e->state92++;
        }
        break;
    case 3:
        fn_800FE808(e, e->value7B4 * step, e->transform.rotation.y);
        e->valueA8 -= step;
        if (e->valueA8 <= 0.0f) {
            e->valueA8 = (f32)random_count(e, 15) * 2.0f;
            e->valueA8 *= 0.5f;
            e->state92 = 1;
        }
        break;
    }
    fn_800E36CC(e);
    if (e->transform.rotation.x > 0.0f) {
        e->transform.rotation.x -= 0.08f;
        WRAP(e->transform.rotation.x);
        if (e->transform.rotation.x < 0.0f) {
            e->transform.rotation.x = 0.0f;
        }
    } else if (e->transform.rotation.x < 0.0f) {
        e->transform.rotation.x += 0.08f;
        WRAP(e->transform.rotation.x);
        if (e->transform.rotation.x > 0.0f) {
            e->transform.rotation.x = 0.0f;
        }
    }
    e->valueA4 -= step;
    e->value7CC -= step;
    if (e->value7CC <= 0.0f) {
        fn_800FE8C0(e, 3, 0);
    } else if (e->valueA4 < 0.0f) {
        fn_800FE8C0(e, 1, 4);
    } else if (!(e->flags174 & 0x80)) {
        fn_800FE8C0(e, 1, 6);
    }
}
