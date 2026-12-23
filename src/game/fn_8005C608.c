#include "game.h"

#define PI 3.1415927f
#define TAU 6.2831855f

#define WRAP(a)                 \
    while ((a) >= PI) {         \
        (a) -= TAU;             \
    }                           \
    while ((a) <= -PI) {        \
        (a) += TAU;             \
    }

#define GAME lbl_803381B0
#define PLAYER ((GameEntity *)&lbl_802C6280)

/* A grab-table entry: eight bytes, the first two the frame range fn_800FE6DC tests. lbl_80217C20 is read as
   bytes here and passed to the grab functions as entries. */
typedef struct {
    u8 frame0;
    u8 frame1;
    u8 byte2;
    u8 byte3;
    u8 pad4;
    u8 sound5;
    u8 pad6;
    u8 sound7;
} GrabEntry;

extern u8 lbl_80214318[][0x38];
extern u8 lbl_80217C20[][8];
extern u8 lbl_80217C48[][0x38]; /* two runs of five, each indexed by state93 */

u32 fn_8019D630(void);
f32 fn_8019D704(void);
int fn_800E348C(GameEntity *, int, int, int, int);
int fn_80129E1C(GameEntity *, int, int);
void fn_800A241C(GameEntity *, void (*)(GameEntity *), int);
void fn_80012E44(GameEntity *);
int fn_8005D4C4(GameEntity *);
void fn_8005D564(GameEntity *, int, int);
int fn_800E36CC(GameEntity *);
f32 fn_800E93E8(f32, f32, f32);
void fn_800A26D0(GameEntity *);
void fn_80018DA8(GameEntity *);
void fn_800A0C40(GameEntity *, const GameVec3 *, int, f32);
void fn_800A1780(GameEntity *, const GameVec3 *, f32);
void fn_800A1924(GameEntity *, const GameVec3 *, const GameVec3 *, int, int);
int fn_800FAC90(GameEntity *, int, f32);
void fn_800FAD58(int, GameEntity *);
void fn_800FE664(GameEntity *, const GrabEntry *);
int fn_800FE6DC(GameEntity *, const GrabEntry *, int);
void fn_800FE8C0(GameEntity *, int, int);
void fn_800DD9A0(GameEntity *, const void *);
void fn_800E9668(GameTransform *, const GameVec3 *);
void fn_800067D0(s8, u32, const GameVec3 *, const GameVec3 *, const GameVec3 *, GameVec3 *, GameVec3 *, s32);
void fn_800F89C4(GameMatrix, GameVec3);
void PSMTXMultVec(GameMatrix, GameVec3 *, GameVec3 *);
void PSVECAdd(GameVec3 *, GameVec3 *, GameVec3 *);
GameEntity *fn_800A1CC4(GameEntity *, int);
void *fn_800A031C(s32, GameVec3 *, GameVec3 *, f32);
void fn_800133F8(GameEntity *, int);
void fn_800FE808(GameEntity *, f32, f32);

/* A state machine run on state92, with the same steps as fn_8000DE04: picks a side and state93 (0),
   turns toward angle2EC until the animation ends or fn_8005D4C4 passes (1), sets up the table entry
   for state93 (2), runs it until the animation ends or a target is found (3), then plays the
   follow-up animation and leaves the state (4, 5). */
void fn_8005C608(GameEntity *e) {
    GameVec3 v;
    GameVec3 a;
    GameVec3 b;
    f32 step = GAME->value52484;
    GameEntity *p = PLAYER;
    f32 frame;
    s32 n;

    switch (e->state92) {
    case 0:
        if (p->transform.position.z > e->transform.position.z) {
            e->angle2EC = 0.0f;
        } else {
            e->angle2EC = PI;
        }
        if (fn_8019D630() & 1) {
            e->state93 = 1;
        } else {
            e->state93 = 2;
        }
        if (e->state93 & 1) {
            fn_800E348C(e, 0x7C, 0, 0x10, 4);
            fn_8005D564(e, 1, 1);
        } else {
            fn_800E348C(e, 0x85, 0, 0x10, 4);
            fn_8005D564(e, 0, 0);
        }
        v.x = 0.0f;
        if (e->state93 & 1) {
            v.y = 130.0f;
        } else {
            v.y = 30.0f;
        }
        if (e->angle2EC > PI / 2) {
            v.z = -100.0f;
        } else {
            v.z = 100.0f;
        }
        fn_800A1780(e, &v, 1.1f);
        if (e->state1041 == 1) {
            e->state830 = 0xFF;
        }
        e->countFB4 = 0;
        e->value796 = 0;
        e->valueA8 = 4.0f;
        e->toggle7D2 = 0;
        if (e->state94 == 8) {
            e->toggle7D2 = 3;
        }
        e->state92++;
    case 1:
        if (fn_800E36CC(e) != 0 || fn_8005D4C4(e) != 0) {
            e->state92++;
        }
        e->transform.rotation.y += fn_800E93E8(e->transform.rotation.y, e->angle2EC, step * 0.20943952f);
        WRAP(e->transform.rotation.y)
        frame = e->valueF4;
        if (!(e->state93 & 1)) {
            if (frame == 10.0f || frame == 20.0f) {
                fn_80129E1C(e, 0xF, 0);
            }
        }
        break;
    case 2:
        fn_80129E1C(e, 0x34, 0);
        if (e->angle2EC < PI / 2) {
            e->transform.rotation.y = 0.0f;
        } else {
            e->transform.rotation.y = PI;
        }
        e->flag7D0++;
        fn_800FE664(e, (const GrabEntry *)lbl_80217C20[e->state93]);
        if (e->state93 == 2) {
            fn_8005D564(e, 0, 1);
        } else {
            fn_8005D564(e, 1, 1);
        }
        e->countFB4 = 0;
        e->value796 = 0;
        e->value7C4 = fn_8019D704() * 30.0f + 70.0f;
        e->state92++;
    case 3:
        if (fn_800FE6DC(e, (const GrabEntry *)lbl_80217C20[e->state93], e->value796) != 0) {
            n = fn_800FAC90(e, e->state93, 55080.0f);
            if (n > 0) {
                if (e->value796 == 0) {
                    fn_800FAD58(n, e);
                }
                e->value796 = 1;
                if (e->state1041 == 1) {
                    fn_800A26D0(e);
                }
                fn_80018DA8(e);
                v.x = 0.0f;
                v.y = e->value7C * 110.0f;
                v.z = 0.0f;
                fn_800A0C40(e, &v, 1, 2.0f);
                if (e->state95 == 0) {
                    e->state92 = 4;
                }
            } else {
                fn_800DD9A0(e, lbl_80217C48[e->state93]);
                fn_800DD9A0(e, lbl_80217C48[e->state93 + 5]);
            }
        }
        if ((f32)(s32)lbl_80217C20[e->state93][1] < e->valueF4) {
            e->state830 = 0;
        }
        fn_800E9668(&e->transform, &e->offset268);
        if (fn_800E36CC(e) != 0) {
            e->state830 = 0;
            e->value796 = 0;
            if (e->state1041 == 1) {
                fn_800A26D0(e);
            }
            fn_8005D564(e, 0, 0);
            e->flags7A8 &= ~0x100;
            e->timer7DC = 0.0f;
            fn_800FE8C0(e, 1, 1);
        }
        break;
    case 4:
        switch (e->state93) {
        case 0:
            fn_800E348C(e, 0x38, 0, 0x10, 1);
            break;
        case 1:
            fn_800E348C(e, 0x36, 0, 0x10, 1);
            break;
        case 2:
            fn_800E348C(e, 0x39, 0, 0x10, 1);
            break;
        case 3:
            fn_800E348C(e, 0x37, 0, 0x10, 1);
            break;
        }
        if (e->state93 != 1) {
            fn_8005D564(e, 1, 1);
        }
        fn_800A241C(e, fn_80012E44, 0x708);
        e->state830 = 0;
        fn_80018DA8(e);
        v.x = 0.0f;
        v.y = e->value7C * 110.0f;
        v.z = 0.0f;
        fn_800A0C40(e, &v, 1, 2.0f);
        if (e->timer7DC <= 0.0f) {
            e->timer7DC = 240.0f;
        }
        e->flags7A8 &= ~0x10;
        a.x = 0.0f;
        a.y = 60.0f;
        a.z = 0.0f;
        b.x = 30.0f;
        b.y = 0.0f;
        b.z = 90.0f;
        fn_800A1924(e, &a, &b, 4, 1);
        e->state92++;
    case 5:
        if (fn_800E36CC(e) != 0) {
            e->value796 = 0;
            e->state830 = 0;
            fn_800FE8C0(e, 1, 7);
        }
        fn_800E9668(&e->transform, &e->offset268);
        break;
    }
}

/* A state machine run on state92. Every call turns rotation.y toward position19E8 of the work area. Animation 0x81
   plays to its end (0, 1), then 0x7F (2, 3); after a count of 2 in valueA4 (4), animation 0x80 starts and
   fn_800A031C is called with a point offset from the entity and one 200 above the entity fn_800A1CC4 finds, or above
   this one if there is none (5). The state is left through fn_800133F8 when that animation ends (6). */
void fn_8005CD2C(GameEntity *e) {
    GameVec3 v;
    GameVec3 a;
    GameMatrix m;
    GameEntity *other;
    f32 step = GAME->value52484;
    f32 angle;

    fn_800067D0(e->group794, e->flags8C & 0x80000, &e->transform.position, &e->transform.rotation, NULL, &v, &a, 0);
    angle = fn_800E91BC(&v, &GAME->position19E8);
    e->transform.rotation.y += fn_800E93E8(a.y, angle, step * 0.10471976f * 2.0f);
    WRAP(e->transform.rotation.y)

    switch (e->state92) {
    case 0:
        fn_800E348C(e, 0x81, 0, 0, 4);
        fn_8005D564(e, 1, 1);
        e->state92++;
    case 1:
        if (fn_800E36CC(e) != 0) {
            e->state92++;
        }
        break;
    case 2:
        fn_800E348C(e, 0x7F, 0, 0, 4);
        fn_8005D564(e, 0, 1);
        e->state92++;
    case 3:
        if (fn_800E36CC(e) != 0) {
            e->state92++;
        }
        break;
    case 4:
        e->valueA4 += step;
        if (e->valueA4 >= 2.0f) {
            e->state92++;
        }
        break;
    case 5:
        fn_800E348C(e, 0x80, 0, 0, 4);
        e->value7C4 = fn_8019D704() * 30.0f + 70.0f;
        fn_8005D564(e, 1, 1);
        fn_80129E1C(e, 0x3A, 0);
        fn_80129E1C(e, 0x3E, 0);
        v.x = e->value78 * -20.2f;
        v.y = e->value7C * 103.0f;
        v.z = e->scale80 * 8.0f;
        fn_800F89C4(m, e->transform.rotation);
        PSMTXMultVec(m, &v, &v);
        PSVECAdd(&e->transform.position, &v, &v);
        other = fn_800A1CC4(e, 0x89);
        if (other != NULL) {
            a = other->transform.position;
        } else {
            a = e->transform.position;
        }
        a.y += 200.0f;
        fn_800A031C(0x90, &v, &a, 60.0f);
        e->state92++;
    case 6:
        if (fn_800E36CC(e) != 0) {
            fn_8005D564(e, 0, 0);
            fn_800133F8(e, 0);
        }
        break;
    }
}

void fn_8005D0CC(void) {
}

/* A state machine run on state92, with the same steps as fn_8000EFD8: sets rotation.y to 0 or PI by
   which side of lbl_802C6280 the entity is on along z and sets its speeds (0), adds to value7EC until
   valueF4 passes 10 (1), then also moves it with fn_800FE808 until value7EC is at most 6 * step (2, 3).
   Advances when fn_800E36CC returns nonzero (4; 5, 6), then moves it until it is at or below referenceY
   with state7E7 clear and value7EC not positive, and leaves through fn_800FE8C0 (7, 8). */
void fn_8005D0D0(GameEntity *e) {
    f32 step = GAME->value52484;
    GameEntity *p = PLAYER;

    switch (e->state92) {
    case 0:
        fn_800E348C(e, 3, 0, 0x10, 6);
        if (p->transform.position.z > e->transform.position.z) {
            e->transform.rotation.y = 0.0f;
        } else {
            e->transform.rotation.y = PI;
        }
        e->state7E7 = 1;
        e->value7EC = 16.0f;
        e->speed7F0 = 11.2f;
        e->flags7E8 = 0x80000101;
        if (e->transform.rotation.y <= PI / 2) {
            e->flags7E8 = 0x82000101;
        } else {
            e->flags7E8 = 0x81000101;
        }
        if (e->state94 == 0x14) {
            fn_80129E1C(e, 0x42, 0);
        }
        e->state92++;
    case 1:
        if (e->value7EC > 0.0f) {
            e->value7EC += step * 1.4f;
        } else {
            e->value7EC += step * 0.7f;
        }
        if (e->valueF4 > 10.0f) {
            e->state92++;
        }
        fn_800E36CC(e);
        break;
    case 2:
        fn_800E348C(e, 0x16, 0, 0x11, 6);
        e->state92++;
    case 3:
        if (e->value7EC > 0.0f) {
            e->value7EC += step * 1.4f;
        } else {
            e->value7EC += step * 0.7f;
        }
        fn_800FE808(e, e->speed7F0 * step, e->transform.rotation.y);
        if (e->value7EC <= step * 6.0f) {
            e->state92++;
        }
        fn_800E36CC(e);
        break;
    case 4:
        e->flags7A8 |= 0x40;
        e->value7EC = step * 1.8f;
        if (fn_800E36CC(e) != 0) {
            e->state92++;
        }
        break;
    case 5:
        fn_800E348C(e, 0x17, 0, 0x10, 6);
        fn_80129E1C(e, 2, 0);
        e->state92++;
    case 6:
        e->value7EC += step * 1.4f;
        if (fn_800E36CC(e) != 0) {
            e->state92++;
        }
        break;
    case 7:
        fn_800E348C(e, 0x18, 0, 0x10, 6);
        fn_80129E1C(e, 0xD, 0);
        e->value7C4 = fn_8019D704() * 30.0f + 70.0f;
        e->flags8C &= ~0x8000;
        e->value796 = 0;
        e->speed7F0 = 9.0f;
        e->state92++;
    case 8:
        fn_800E36CC(e);
        if (e->value796 == 0) {
            fn_800DD9A0(e, lbl_80214318[9]);
        } else {
            e->flags8C |= 0x8000;
        }
        fn_800FE808(e, e->speed7F0 * step, e->transform.rotation.y);
        if (e->transform.position.y <= e->referenceY && e->state7E7 == 0 && e->value7EC <= 0.0f) {
            e->flags8C |= 0x8000;
            e->flags7A8 &= ~0x40;
            if (e->state1041 == 1) {
                fn_800A26D0(e);
            }
            fn_800FE8C0(e, 1, 1);
        }
        break;
    }
}
