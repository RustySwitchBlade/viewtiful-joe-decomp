#include "game.h"

#define PI 3.1415927f
#define TAU 6.2831855f
#define WRAP(a) while ((a) >= PI) (a) -= TAU; while ((a) <= -PI) (a) += TAU

u32 fn_8019D630(void);
int fn_800E348C(GameEntity *, int, int, int, int);
int fn_800E36CC(GameEntity *);
f32 fn_800E9124(const GameVec3 *a, const GameVec3 *b);
f32 fn_800E93E8(f32, f32, f32);
void fn_800F89C4(GameMatrix m, GameVec3 angles);
void PSMTXMultVec(GameMatrix m, const GameVec3 *in, GameVec3 *out);
void fn_800DD9A0(void *, void *);
void fn_800FE8C0(GameEntity *, int, int);

extern u8 lbl_80217F68[];

/* 2 + flags98 + a random number from 0 to mask */
static inline s32 random_count(GameEntity *e, s32 mask) {
    s32 random = fn_8019D630() & mask;
    s32 base = e->flags98 + 2;

    return random + base;
}

/* State 0 turns rotation.x towards the point 110 above the player; if that is more than PI / 2 from 0 it is
   mirrored and angle2EC is PI instead of 0. State 1 moves by value7B4 along the entity's rotation while
   rotation.y turns to angle2EC, and changes state on value796 (while value797 is 0), on flag 0x20 or
   0x100000 of flags174, or when valueA4 runs out */
void fn_8005E814(GameEntity *e) {
    GameMatrix m;
    GameVec3 delta;
    GameEntity *player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;
    f32 angle;

    switch (e->state92) {
    case 0:
        fn_800E348C(e, 0, 0, 5, 3);
        e->valueA4 = (f32)random_count(e, 15) * 4.0f;
        e->flags8C |= 0x00800000;
        delta = player->transform.position;
        delta.y += 110.0f;
        angle = -fn_800E9124(&e->transform.position, &delta);
        e->transform.rotation.x += fn_800E93E8(e->transform.rotation.x, angle, PI);
        WRAP(e->transform.rotation.x);
        if (e->transform.rotation.x < PI / 2 && e->transform.rotation.x > -PI / 2) {
            e->angle2EC = 0.0f;
        } else {
            e->angle2EC = PI;
            e->transform.rotation.x = PI - e->transform.rotation.x;
        }
        WRAP(e->transform.rotation.x);
        e->value7B4 = 15.0f;
        e->state92++;
    case 1:
        fn_800E36CC(e);
        e->transform.rotation.y += fn_800E93E8(e->transform.rotation.y, e->angle2EC, 0.13962634f);
        WRAP(e->transform.rotation.y);
        delta.x = 0.0f;
        delta.y = 0.0f;
        delta.z = e->value7B4 * step;
        fn_800F89C4(m, e->transform.rotation);
        PSMTXMultVec(m, &delta, &delta);
        e->transform.position.x += delta.x;
        e->transform.position.y += delta.y;
        e->transform.position.z += delta.z;
        e->valueA4 -= step;
        if (e->value796 != 0 && e->value797 == 0) {
            fn_800FE8C0(e, 1, 5);
        } else if (e->flags174 & 0x20) {
            fn_800FE8C0(e, 1, 3);
        } else if (e->flags174 & 0x00100000) {
            fn_800FE8C0(e, 1, 3);
        } else if (e->valueA4 < 0.0f) {
            fn_800FE8C0(e, 3, 0);
        } else {
            fn_800DD9A0(e, lbl_80217F68);
        }
        break;
    }
}
