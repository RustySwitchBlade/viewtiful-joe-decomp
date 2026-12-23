/* Four entity state machines run by state92: a grabbing enemy's (fn_8000DE04), fn_8000EA0C,
   fn_8000EFD8 and fn_8000F3E0. They share this file: the pools of the first three end 4 mod 8
   (0x801F725C, 0x801F7294 and 0x801F72BC), right where the next one's pool starts. */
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

/* A grab-table entry: eight bytes, the second the frame the hold ends on. lbl_80214860 is read as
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

/* A spark offset (lbl_802148C0): a position offset and a spin, one per attack step. */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 spin;
} SparkOffset;

extern u8 lbl_80214860[][8];
extern SparkOffset lbl_802148C0[];
extern u8 lbl_80214318[][0x38];

u32 fn_8019D630(void);
void fn_800FE8D8(GameEntity *, int, int, int, int);
int fn_800E348C(GameEntity *, int, int, int, int);
void fn_800A1780(GameEntity *, const GameVec3 *, f32);
int fn_800E36CC(GameEntity *);
int fn_8000DD44(GameEntity *);
int fn_800FAC90(GameEntity *, int, f32);
f32 fn_800E93E8(f32, f32, f32);
f32 fn_800E9F74(f32, int);
GameWorldObject *fn_800C513C(int, int, GameVec3 *);
int fn_80129E1C(GameEntity *, int, int);
void fn_800FE664(GameEntity *, const GrabEntry *);
void fn_80018CF0(GameEntity *, int, int);
int fn_800FE6DC(GameEntity *, const GrabEntry *, int);
void fn_800FAD58(int, GameEntity *);
void fn_800FE808(GameEntity *, f32, f32);
void fn_800A26D0(GameEntity *);
void fn_80018DA8(GameEntity *);
void fn_800A0C40(GameEntity *, const GameVec3 *, int, f32);
void fn_800DD9A0(GameEntity *, const void *);
void fn_800E9668(GameTransform *, const GameVec3 *);
void fn_800FE8C0(GameEntity *, int, int);
void fn_800A241C(GameEntity *, void (*)(GameEntity *), int);
void fn_800A1924(GameEntity *, const GameVec3 *, const GameVec3 *, int, int);
void fn_80012E44(GameEntity *);


#define IS_BIG(e) ((e)->state94 == 8 || (e)->state94 == 0x81)

/* A grabbing enemy's state machine: picks a side and a hold (0), approaches and waits for
   its range (1), turns and starts the hold (2), holds the player and lets go when the hold's
   frame passes (3), or breaks off and jumps away (4, 5). */
void fn_8000DE04(GameEntity *e) {
    GameVec3 v;
    GameVec3 a;
    GameVec3 b;
    f32 step = GAME->value52484;
    GameEntity *p = PLAYER;
    GameWorldObject *o;
    f32 range;
    s32 n;
    f32 frame;

    switch (e->state92) {
    case 0:
        if (e->count7D4 == 0) {
            if (IS_BIG(e)) {
                fn_800FE8D8(e, 1, 0xC, 2, 0);
                break;
            }
        }
        if (p->transform.position.z > e->transform.position.z) {
            e->angle2EC = 0.0f;
        } else {
            e->angle2EC = PI;
        }
        e->state93 = fn_8019D630() & 3;
        if (IS_BIG(e)) {
            e->state93 += 4;
            e->flags17C &= ~0x00C00000;
            e->flags17C |= 0x4000;
            e->flags17C &= ~0x8000;
            if (e->state93 & 1) {
                fn_800E348C(e, 0x4A, 0, 0x10, 4);
            } else {
                fn_800E348C(e, 0x4C, 0, 0x10, 4);
            }
            v.x = 0.0f;
            if (e->state93 & 1) {
                v.y = 90.0f;
            } else {
                v.y = 30.0f;
            }
            if (e->angle2EC > PI / 2) {
                v.z = -120.0f;
            } else {
                v.z = 120.0f;
            }
            if (e->state94 == 0x81) {
                e->state830 = 0xF0;
            }
        } else {
            if (e->state93 & 1) {
                fn_800E348C(e, 0xC, 0, 0x10, 4);
            } else {
                fn_800E348C(e, 0xD, 0, 0x10, 4);
            }
            v.x = 0.0f;
            if (e->state93 & 1) {
                v.y = 80.0f;
            } else {
                v.y = 30.0f;
            }
            if (e->angle2EC > PI / 2) {
                v.z = -100.0f;
            } else {
                v.z = 100.0f;
            }
        }
        fn_800A1780(e, &v, 1.1f);
        if (e->state1041 == 1) {
            e->state830 = 0xFF;
        }
        e->countFB4 = 0;
        e->value796 = 0;
        e->valueA8 = 4.0f;
        e->toggle7D2 = 0;
        if (IS_BIG(e)) {
            e->toggle7D2 = 3;
        }
        if (GAME->flagsAA4 & 0x40000000) {
            e->index9C = 0;
        } else {
            e->index9C = 1;
        }
        e->state92++;
    case 1:
        if (fn_800E36CC(e) != 0) {
            e->state92++;
        } else if (fn_8000DD44(e) != 0) {
            range = 32400.0f;
            if (IS_BIG(e)) {
                range *= 1.6f;
            }
            if (fn_800FAC90(e, e->state93, range) > 0 || ((GAME->flagsAA4 & 0x40000000) && e->index9C != 0)) {
                e->state92 = 2;
            }
        }
        e->transform.rotation.y += fn_800E93E8(e->transform.rotation.y, e->angle2EC, step * 0.20943952f);
        WRAP(e->transform.rotation.y)
        e->valueA8 += step;
        if (e->valueA8 >= 11.0f) {
            e->valueA8 -= 11.0f;
            v.x = e->transform.position.x + 0.0f;
            v.y = e->transform.position.y + 135.0f;
            v.z = e->transform.position.z + 0.0f;
            o = fn_800C513C(0x119, 1, &v);
            if (o != NULL) {
                o->group24C = e->group794;
                o->flags248 |= 0x00040000;
                o->position.x += lbl_802148C0[e->toggle7D2].x;
                o->position.y += lbl_802148C0[e->toggle7D2].y;
                if (e->transform.rotation.y < PI / 2) {
                    o->position.z -= lbl_802148C0[e->toggle7D2].z;
                } else {
                    o->position.z += lbl_802148C0[e->toggle7D2].z;
                }
                o->vector58.y = 1.3f;
                if (e->transform.rotation.y < PI / 2) {
                    o->vector74.x = -lbl_802148C0[e->toggle7D2].spin * 360.0f / 4096.0f;
                    o->vector74.z = lbl_802148C0[e->toggle7D2].spin * 360.0f / 4096.0f;
                } else {
                    o->vector74.x = lbl_802148C0[e->toggle7D2].spin * 360.0f / 4096.0f;
                    o->vector74.z = -lbl_802148C0[e->toggle7D2].spin * 360.0f / 4096.0f;
                }
                o->value9C = 0.1f;
                o->flagsD0 |= 0x2000;
                e->toggle7D2++;
            }
        }
        if (!IS_BIG(e)) {
            frame = e->valueF4;
            if (e->state93 & 1) {
                if (frame == 10.0f || frame == 30.0f) {
                    fn_80129E1C(e, 0xE, 0);
                }
            } else {
                if (frame == 10.0f || frame == 20.0f) {
                    fn_80129E1C(e, 0xF, 0);
                }
            }
        }
        break;
    case 2:
        fn_80129E1C(e, 0, 0);
        if (e->angle2EC < PI / 2) {
            e->transform.rotation.y = 0.0f;
        } else {
            e->transform.rotation.y = PI;
        }
        e->flag7D0++;
        if (IS_BIG(e)) {
            fn_800FE664(e, (const GrabEntry *)lbl_80214860[e->state93]);
        } else {
            fn_800FE664(e, (const GrabEntry *)lbl_80214860[e->state93]);
            switch (e->state93) {
            case 0:
                fn_80018CF0(e, 1, 1);
                break;
            case 1:
                break;
            case 2:
                fn_80018CF0(e, 0, 1);
                break;
            case 3:
                fn_80018CF0(e, 1, 1);
                break;
            }
        }
        if (e->state93 == 2) {
            fn_80018CF0(e, 0, 1);
        }
        e->countFB4 = 0;
        e->value796 = 0;
        e->state92++;
    case 3:
        if (fn_800FE6DC(e, (const GrabEntry *)lbl_80214860[e->state93], e->value796) != 0) {
            range = 32400.0f;
            if (IS_BIG(e)) {
                range *= 1.6f;
            }
            n = fn_800FAC90(e, e->state93, range);
            if (n > 0) {
                if (e->value796 == 0) {
                    fn_800FAD58(n, e);
                }
                e->value796 = 1;
                if (IS_BIG(e)) {
                    if (e->state1041 == 1) {
                        fn_800A26D0(e);
                    }
                    fn_80018DA8(e);
                    v.x = 0.0f;
                    v.y = e->value7C * 110.0f;
                    v.z = 0.0f;
                    fn_800A0C40(e, &v, 1, 2.0f);
                    e->state830 = 0;
                } else {
                    e->state92 = 4;
                    e->value7C8 -= 1.0f;
                }
            } else {
                fn_800DD9A0(e, lbl_80214318[e->state93]);
                if (IS_BIG(e)) {
                    const u8 *t2 = lbl_80214318[10];
                    const u8 *t3 = lbl_80214318[14];
                    fn_800DD9A0(e, t2);
                    fn_800DD9A0(e, t3);
                }
            }
        }
        if ((f32)(s32)lbl_80214860[e->state93][1] < e->valueF4) {
            e->state830 = 0;
            if (e->state1041 == 1) {
                fn_800A26D0(e);
            }
        }
        if (fn_800E36CC(e) != 0) {
            e->state830 = 0;
            if (e->value796 == 0) {
                e->value7C8 += 1.0f;
            }
            e->value796 = 0;
            if (e->state1041 == 1) {
                fn_800A26D0(e);
            }
            fn_80018CF0(e, 0, 0);
            if (IS_BIG(e)) {
                e->flags7A8 &= ~0x100;
                e->timer7DC = 0.0f;
                if (e->value7C8 >= 3.0f) {
                    fn_800FE8C0(e, 1, 0x10);
                } else {
                    fn_800FE8D8(e, 1, 1, 3, 0);
                }
            } else {
                fn_800FE8D8(e, 1, 1, 3, 0);
            }
        }
        fn_800E9668(&e->transform, &e->offset268);
        if (e->state94 == 0x14) {
            e->value7EC = step * 1.8f;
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
            fn_80018CF0(e, 1, 1);
        }
        fn_800A241C(e, fn_80012E44, 0x708);
        e->state830 = 0;
        fn_80018DA8(e);
        v.x = 0.0f;
        v.y = e->value7C * 110.0f;
        v.z = 0.0f;
        fn_800A0C40(e, &v, 1, 2.0f);
        a.x = 0.0f;
        a.y = 30.0f;
        a.z = 0.0f;
        b.x = 30.0f;
        b.y = 0.0f;
        b.z = 60.0f;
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

/* Turns toward the player's side while an animation runs (0, 1), snaps to that side's angle
   (2, 3), moves at a speed that falls each frame until the range test finds a target or the time
   or the speed runs out (4, 5; 6 after a target was found), then plays a last animation and picks
   the next action (7, 8). */
void fn_8000EA0C(GameEntity *e) {
    GameVec3 v;
    f32 step = GAME->value52484;
    GameEntity *p = PLAYER;
    f32 range;
    s32 n;

    switch (e->state92) {
    case 0:
        fn_800E348C(e, 0xD, 0, 0x10, 6);
        if (p->transform.position.z > e->transform.position.z) {
            e->angle2EC = 0.0f;
        } else {
            e->angle2EC = PI;
        }
        v.x = 0.0f;
        v.y = 30.0f;
        if (e->angle2EC > PI / 2) {
            v.z = -100.0f;
        } else {
            v.z = 100.0f;
        }
        fn_800A1780(e, &v, 1.1f);
        e->countFB4 = 0;
        e->value796 = 0;
        e->valueA4 = 0.0f;
        e->state92++;
    case 1:
        e->transform.rotation.y += fn_800E93E8(e->transform.rotation.y, e->angle2EC, step * 0.20943952f);
        WRAP(e->transform.rotation.y)
        e->valueA4 = fn_800E9F74(e->valueA4 + step, 2);
        if (e->valueA4 >= 30.0f) {
            e->valueA4 = 0.0f;
            GAME->flagsAAC |= 0x80000000;
            p->value28E4 = e->value1042;
            p->value28E5 = e->value1043;
            p->value28D0 = e->transform.position.y;
        } else {
            GAME->flagsAAC &= ~0x80000000;
        }
        if (fn_800E36CC(e) != 0) {
            e->state92++;
        }
        break;
    case 2:
        fn_800E348C(e, 0x12, 0, 0x10, 4);
        if (p->transform.position.z > e->transform.position.z) {
            e->transform.rotation.y = 0.0f;
        } else {
            e->transform.rotation.y = PI;
        }
        e->state92++;
    case 3:
        fn_800E9668(&e->transform, &e->offset268);
        if (fn_800E36CC(e) != 0) {
            e->state92++;
        }
        break;
    case 4:
        fn_800E348C(e, 0x13, 0, 0x11, 2);
        e->flags8C &= ~0x8000;
        e->value796 = 0;
        e->valueA4 = 0.0f;
        e->valueA8 = 21.0f;
        fn_80129E1C(e, 0xC, 0);
        e->state92++;
    case 5:
        fn_800E36CC(e);
        fn_800FE808(e, e->valueA8 * step, e->transform.rotation.y);
        e->valueA4 += step;
        e->valueA8 -= step;
        range = 32400.0f;
        if (IS_BIG(e)) {
            range *= 1.6f;
        }
        n = fn_800FAC90(e, 0, range);
        if (n > 0) {
            if (e->state1041 == 1) {
                fn_800A26D0(e);
            }
            if (e->value796 == 0) {
                fn_800FAD58(n, e);
            }
            e->value796 = 1;
            e->state92 = 6;
        } else if (e->value796 != 0) {
            e->flags8C |= 0x02100000;
            fn_800FE8C0(e, 1, 0x16);
        } else if (e->valueA4 >= 30.0f || e->valueA8 <= 0.0f) {
            e->state92 = 7;
        } else {
            fn_800DD9A0(e, lbl_80214318[8]);
        }
        break;
    case 6:
        fn_800E36CC(e);
        fn_800FE808(e, e->valueA8 * step, e->transform.rotation.y);
        e->valueA4 += step;
        e->valueA8 -= step;
        if (e->valueA4 >= 30.0f || e->valueA8 <= 0.0f) {
            e->state92++;
        }
        break;
    case 7:
        fn_800E348C(e, 0x14, 0, 0x10, 4);
        e->flags8C |= 0x8000;
        e->value796 = 0;
        e->flags7A8 &= ~0x10;
        e->state92++;
    case 8:
        if (fn_800E36CC(e) != 0) {
            if (e->state1041 == 1) {
                fn_800A26D0(e);
            }
            if (e->transform.position.y > e->referenceY + 20.0f && e->state7E7 == 0) {
                e->state7E7 |= 1;
            }
            if (e->transform.position.y > e->referenceY + 20.0f && e->state7E7 == 0) {
                fn_800FE8C0(e, 1, 8);
            } else if (e->value1042 != 0) {
                fn_800FE8C0(e, 1, 0);
            } else {
                fn_800FE8C0(e, 1, 1);
            }
        }
        break;
    }
}

/* Sets rotation.y to 0 or PI by which side of lbl_802C6280 the entity is on along z and sets its
   speeds (0), then moves it with fn_800FE808 while adding to value7EC, until valueF4 passes 10 (1)
   and until value7EC is at most 6 * step (2, 3). Advances when fn_800E36CC returns nonzero (4; 5, 6),
   then moves it again until it is at or below referenceY with state7E7 clear and value7EC not
   positive, and leaves through fn_800FE8C0 (7, 8). */
void fn_8000EFD8(GameEntity *e) {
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
        e->speed7F0 = 5.6f;
        e->flags7E8 = 0x80000101;
        if (e->transform.rotation.y <= PI / 2) {
            e->flags7E8 = 0x82000101;
        } else {
            e->flags7E8 = 0x81000101;
        }
        e->state92++;
    case 1:
        if (e->value7EC > 0.0f) {
            e->value7EC += step * 1.4f;
        } else {
            e->value7EC += step * 0.7f;
        }
        fn_800FE808(e, e->speed7F0 * step, e->transform.rotation.y);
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
        if (e->state94 == 0x14) {
            fn_80129E1C(e, 0x35, 0);
        } else {
            fn_80129E1C(e, 2, 0);
        }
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
        e->flags8C &= ~0x8000;
        e->value796 = 0;
        e->speed7F0 = 6.0f;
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
        } else {
            e->value7EC += step * 1.4f;
        }
        break;
    }
}

/* Sets rotation.y to 0 or PI, whichever half it is in, and value7EC to 8 (0), then adds to value7EC
   until the entity is at or below referenceY with state7E7 clear and value7EC not positive, and
   leaves through fn_800FE8C0 (1). */
void fn_8000F3E0(GameEntity *e) {
    f32 step = GAME->value52484;
    u32 variant = e->flags98 & 7;
    u32 n = (e->flags98 & 3) + 3;

    switch (e->state92) {
    case 0:
        fn_800E348C(e, 3, variant, 0x10, n);
        e->state7E7 = 1;
        if (e->transform.rotation.y < PI / 2) {
            e->transform.rotation.y = 0.0f;
        } else {
            e->transform.rotation.y = PI;
        }
        e->value7EC = 8.0f;
        e->flags7E8 = 0x80000100;
        if (e->transform.rotation.y <= PI / 2) {
            e->flags7E8 = 0x82000100;
        } else {
            e->flags7E8 = 0x81000100;
        }
        e->state92++;
    case 1:
        fn_800E36CC(e);
        if (e->transform.position.y <= e->referenceY && e->state7E7 == 0 && e->value7EC <= 0.0f) {
            if (e->transform.position.y > e->referenceY + 20.0f && e->state7E7 == 0) {
                e->state7E7 |= 1;
            }
            if (e->transform.position.y > e->referenceY + 20.0f && e->state7E7 == 0) {
                fn_800FE8C0(e, 1, 8);
            } else if (e->value1042 != 0) {
                fn_800FE8C0(e, 1, 0);
            } else {
                fn_800FE8C0(e, 1, 1);
            }
        } else if (e->value7EC > 0.0f) {
            e->value7EC += step * 1.4f;
        } else {
            e->value7EC += step * 1.5999999f;
        }
        break;
    }
}
