#include "game.h"
#include "game_entity.h"

int fn_800A42C4(GameEntity *entity, u32 a, int b, u32 flags, int c);
int fn_800E36CC(void *object);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
f32 fn_800E9F74(f32 value, int mode);
void fn_800FE808(GameEntity *entity, f32 speed, f32 angle);
void fn_800FE8C0(GameEntity *entity, int a, int b);
s32 fn_80129D10(s32, s32);
int fn_80129E1C(GameEntity *entity, int sound, int b);
u32 fn_8019D630(void);

#define PI 3.1415927f
#define TAU 6.2831855f

/* Runs the state92 steps 0-6, then adds to value7EC and moves by speed7F0 along rotation.y. */
void fn_800B46A4(GameEntity *e) {
    f32 step = lbl_803381B0->value52484;

    switch (e->state92) {
    case 0:
        fn_800A42C4(e, 0xB, 0xA, 0x10, 0);
        fn_80129E1C(e, 0xF, 1);
        e->state830 = 0;
        if (++e->countFB4 > 3) {
            e->countFB4 = 0;
            e->flags7A8 |= 0x30;
            fn_800FE8C0(e, 1, 0x20);
            return;
        }
        e->value7EC = 15.6f;
        e->speed7F0 = -0.2f;
        e->state7E7 = 2;
        e->flags7E8 = 0x80000100;
        e->state92++;
        break;
    case 1:
        if (e->value7EC <= step + step) {
            e->state92++;
        }
        fn_800E36CC(e);
        break;
    case 2:
        if (e->value7EC <= 0.0f) {
            e->state92++;
        }
        break;
    case 3:
        fn_800A42C4(e, 0x38, 0x17, 0, 0x14);
        fn_800E36CC(e);
        if (e->transform.position.y <= e->referenceY && e->state7E7 == 0) {
            fn_800A42C4(e, 0x38, 0, 0, 8);
            e->state92++;
        }
        break;
    case 4:
        if (fn_800E36CC(e) != 0) {
            e->timerAC = (s32)(fn_8019D630() & 7);
            fn_800A42C4(e, 0x3A, 0, 0, 8);
            e->state92++;
        }
        break;
    case 5:
        fn_800E36CC(e);
        e->timerAC = fn_800E9F74(e->timerAC - step, 2);
        if (e->timerAC <= 0.0f) {
            fn_800A42C4(e, 0x39, 0, 0, 8);
            e->state92++;
        }
        break;
    case 6:
        if (fn_800E36CC(e) != 0) {
            e->state830 = 0;
            if (e->valueFAC <= 0) {
                fn_800FE8C0(e, 3, 0);
            } else {
                fn_800FE8C0(e, 1, 0xF);
            }
        }
        break;
    }

    e->value7EC += step * 1.4f;
    fn_800FE808(e, e->speed7F0 * step, e->transform.rotation.y);
}

/* Runs the state92 steps 0-6 and moves along rotation.y by speed7F0. */
void fn_800B4980(GameEntity *e) {
    f32 step = lbl_803381B0->value52484;

    switch (e->state92) {
    case 0:
        fn_800A42C4(e, 0xB, 0, 0x11, 0);
        fn_80129E1C(e, 0x10, 1);
        e->flags8C |= 0x8000;
        e->state830 = 0;
        e->flags7A8 &= ~0x20;
        if (++e->countFB4 > 7) {
            e->countFB4 = 0;
            e->flags7A8 |= 0x30;
            fn_800FE8C0(e, 1, 0x20);
            return;
        }
        e->state92++;
    case 1:
        e->value7EC = step * 0.9f;
        if (fn_800E36CC(e) != 0) {
            e->state92++;
            e->value7EC = step * 1.8f;
        }
        break;
    case 2:
        if (e->value7EC <= 0.0f) {
            e->state92++;
        }
        break;
    case 3:
        fn_800A42C4(e, 0x38, 0x17, 0, 0x14);
        fn_800E36CC(e);
        if (e->transform.position.y <= e->referenceY && e->state7E7 == 0) {
            fn_800A42C4(e, 0x38, 0, 0, 8);
            e->state92++;
        }
        break;
    case 4:
        if (fn_800E36CC(e) != 0) {
            e->timerAC = (s32)(fn_8019D630() & 7);
            fn_800A42C4(e, 0x3A, 0, 0, 8);
            e->state92++;
        }
        break;
    case 5:
        fn_800E36CC(e);
        e->timerAC = fn_800E9F74(e->timerAC - step, 2);
        if (e->timerAC <= 0.0f) {
            fn_800A42C4(e, 0x39, 0, 0, 8);
            e->state92++;
        }
        break;
    case 6:
        if (fn_800E36CC(e) != 0) {
            e->state830 = 0;
            if (e->valueFAC <= 0) {
                fn_800FE8C0(e, 3, 0);
            } else {
                fn_800FE8C0(e, 1, 0);
            }
        }
        break;
    }

    e->value7EC += step * 1.4f;
    fn_800FE808(e, e->speed7F0 * step, e->transform.rotation.y);
}

/* Runs the state92 steps 0-7, turns towards angle2EC and moves by value7B4. */
void fn_800B4C58(GameEntity *e) {
    f32 step = lbl_803381B0->value52484;

    switch (e->state92) {
    case 0:
        fn_800A42C4(e, 0x45, 0, 4, 1);
        fn_80129E1C(e, 0xE, 1);
        if (++e->countFB4 > 4) {
            e->countFB4 = 0;
            e->flags7A8 |= 0x30;
            fn_800FE8C0(e, 1, 0x20);
            return;
        }
        if (e->transform.position.z >= e->target820.z) {
            e->angle2EC = PI;
        } else {
            e->angle2EC = 0.0f;
        }
        e->state7E7 = 1;
        e->flags7E8 = 0x80000100;
        e->value7EC = 13.0f;
        e->speed7F0 = 0.0f;
        e->value7B4 = -12.0f;
        fn_80129E1C(e, 0xF, 1);
        e->state92++;
    case 1:
        e->value7EC += step * 0.9f;
        if (fn_800E36CC(e) != 0) {
            e->state92++;
        }
        break;
    case 2:
        fn_800A42C4(e, 0x46, 0, 4, 1);
        e->state92++;
    case 3:
        fn_800E36CC(e);
        if (e->transform.position.y <= e->referenceY && e->state7E7 == 0) {
            e->state92++;
        }
        break;
    case 4:
        fn_80129D10(0, 0x4B);
        fn_800A42C4(e, 0x38, 0, 4, 1);
        e->state92++;
    case 5:
        if (fn_800E36CC(e) != 0) {
            e->timerAC = (s32)(fn_8019D630() & 7);
            e->state92++;
        }
        break;
    case 6:
        fn_800E36CC(e);
        e->timerAC = fn_800E9F74(e->timerAC - step, 2);
        if (e->timerAC <= 0.0f) {
            fn_800A42C4(e, 0x39, 0, 0, 8);
            fn_80129E1C(e, 0x11, 1);
            e->state92++;
        }
        break;
    case 7:
        if (fn_800E36CC(e) != 0) {
            if (e->state91 == 7) {
                fn_800FE8C0(e, 1, 0x1F);
            } else {
                fn_800FE8C0(e, 1, 0x19);
            }
        }
        break;
    }

    e->transform.rotation.y += fn_800E93E8(e->transform.rotation.y, e->angle2EC, step * 1.2566371f);
    while (e->transform.rotation.y >= PI) {
        e->transform.rotation.y -= TAU;
    }
    while (e->transform.rotation.y <= -PI) {
        e->transform.rotation.y += TAU;
    }
    e->value7B4 += step * 0.2f;
    if (e->value7B4 > 0.0f) {
        e->value7B4 = 0.0f;
    }
    fn_800FE808(e, e->value7B4 * step, e->angle2EC);
}
