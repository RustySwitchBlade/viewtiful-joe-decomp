/* A state machine built like fn_8000DE04's, but running up to four lbl_80214860 entries in a row:
   picks one of four sequences (0), waits (1), turns and waits for its range (2), starts an entry (3),
   runs it and moves on to the next one or leaves (4). */
#include "game.h"
#include "game_entity.h"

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
#define PLAYER (&lbl_802C6280)

/* An lbl_80214860 entry: eight bytes, the first two the frame range fn_800FE6DC tests. The table is
   read as bytes here and passed to fn_800FE664 and fn_800FE6DC as entries. */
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

/* An offset record (lbl_802148C0): a position offset and a spin, one per 0x119 object spawned. */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 spin;
} SparkOffset;

/* A damage record (fn_800DD9A0): 0x38 bytes, here with the word at 0x34 as flags. */
typedef struct {
    u32 words0[13];
    u32 flags34;
} DamageRecord;

extern u8 lbl_80214860[][8];
extern SparkOffset lbl_802148C0[];
extern DamageRecord lbl_80214318[];

/* Four sequences of four lbl_80214860 indices; value7D3 is the position in the table. */
const u8 lbl_801FA5C0[16] = {
    1, 1, 2, 3,
    1, 0, 3, 2,
    0, 0, 3, 2,
    0, 1, 2, 3,
};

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
int fn_800FE6DC(GameEntity *, const GrabEntry *, int);
void fn_800FAD58(int, GameEntity *);
void fn_800A26D0(GameEntity *);
void fn_800DD9A0(GameEntity *, const void *);
void fn_800E9668(GameTransform *, const GameVec3 *);
void fn_800FE8C0(GameEntity *, int, int);
void fn_800FE808(GameEntity *, f32, f32);

void fn_80051CE4(GameEntity *e) {
    GameVec3 v;
    DamageRecord rec;
    GameEntity *p = PLAYER;
    f32 step = GAME->value52484;
    f32 range = 32400.0f;
    s32 n = 0;
    GameWorldObject *o;
    f32 frame;

    switch (e->state92) {
    case 0:
        e->value7D3 = (fn_8019D630() & 3) << 2;
        if (lbl_801FA5C0[e->value7D3] & 1) {
            fn_800E348C(e, 0xC, 0, 0x10, 4);
        } else {
            fn_800E348C(e, 0xD, 0, 0x10, 4);
        }
        if (p->transform.position.z > e->transform.position.z) {
            e->angle2EC = 0.0f;
        } else {
            e->angle2EC = PI;
        }
        v.x = 0.0f;
        if (lbl_801FA5C0[e->value7D3] & 1) {
            v.y = 80.0f;
        } else {
            v.y = 30.0f;
        }
        if (e->angle2EC > PI / 2) {
            v.z = -100.0f;
        } else {
            v.z = 100.0f;
        }
        fn_800A1780(e, &v, 1.1f);
        e->state830 = 0xFF;
        e->countFB4 = 0;
        e->value796 = 0;
        e->valueA4 = 0.0f;
        e->valueA8 = 4.0f;
        e->toggle7D2 = 0;
        if (GAME->flagsAA4 & 0x40000000) {
            e->index9C = 0;
        } else {
            e->index9C = 1;
        }
        e->state93 = 0;
        e->state92++;
        /* fall through */
    case 1:
        e->valueA4 += step;
        if (e->valueA4 >= 30.0f) {
            v.x = 0.0f;
            if (lbl_801FA5C0[e->value7D3 + 1] & 1) {
                v.y = 80.0f;
            } else {
                v.y = 30.0f;
            }
            if (e->angle2EC > PI / 2) {
                v.z = -100.0f;
            } else {
                v.z = 100.0f;
            }
            fn_800A1780(e, &v, 1.1f);
            e->state92++;
        }
        /* fall through */
    case 2:
        if (fn_800E36CC(e) != 0) {
            e->state92 = 3;
        } else if (fn_8000DD44(e) != 0) {
            if (fn_800FAC90(e, lbl_801FA5C0[e->value7D3] & 1, 32400.0f) > 0 ||
                ((GAME->flagsAA4 & 0x40000000) && e->index9C != 0)) {
                e->state92 = 3;
            }
        }
        e->transform.rotation.y += fn_800E93E8(e->transform.rotation.y, e->angle2EC, step * 0.20943952f);
        WRAP(e->transform.rotation.y)
        e->valueA8 = fn_800E9F74(e->valueA8 + step, 2);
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
        frame = e->valueF4;
        if (lbl_801FA5C0[e->value7D3] & 1) {
            if (frame == 10.0f || frame == 30.0f) {
                fn_80129E1C(e, 0xE, 0);
            }
        } else {
            if (frame == 10.0f || frame == 20.0f) {
                fn_80129E1C(e, 0xF, 0);
            }
        }
        break;
    case 3:
        fn_80129E1C(e, 0, 0);
        if (e->state93 == 0) {
            e->transform.rotation.y = e->angle2EC;
            e->value105F = 0;
        }
        e->value796 = 0;
        fn_800FE664(e, (const GrabEntry *)lbl_80214860[lbl_801FA5C0[e->value7D3]]);
        e->flag7D0++;
        e->state830 = 0xF0;
        e->state92++;
        /* fall through */
    case 4:
        if (fn_800FE6DC(e, (const GrabEntry *)lbl_80214860[lbl_801FA5C0[e->value7D3]], e->value796) != 0) {
            if (e->state94 == 0x81) {
                range *= 1.6f;
            }
            n = fn_800FAC90(e, lbl_801FA5C0[e->value7D3], range);
            if (n > 0) {
                if (e->value796 == 0) {
                    fn_800FAD58(n, e);
                }
                e->value796 = 1;
                e->value105F++;
                if (e->value105F > 3) {
                    fn_800FE8D8(e, 1, 2, 4, lbl_801FA5C0[e->value7D3]);
                }
            } else if (n < 0) {
                rec = lbl_80214318[lbl_801FA5C0[e->value7D3]];
                rec.flags34 |= 0x100;
                fn_800DD9A0(e, &rec);
            }
        }
        if ((e->value7D3 & 3) == 3) {
            if ((f32)(s32)lbl_80214860[lbl_801FA5C0[e->value7D3]][1] < e->valueF4) {
                e->state830 = 0;
            }
        }
        fn_800E9668(&e->transform, &e->offset268);
        if (fn_800E36CC(e) != 0) {
            if (e->value796 == 0) {
                e->value7C8 += 1.0f;
            }
            e->value796 = 0;
            if (e->state94 == 0x81) {
                range *= 1.6f;
            }
            n = fn_800FAC90(e, lbl_801FA5C0[e->value7D3], range);
            if (n == 0) {
                if (e->state1041 == 1) {
                    fn_800A26D0(e);
                }
                e->state830 = 0;
                fn_800FE8D8(e, 1, 1, 1, 0);
            } else {
                e->state93++;
                if (e->state93 > 3) {
                    if (e->value105F > 3) {
                        fn_800FE8C0(e, 1, 7);
                    } else {
                        if (e->state1041 == 1) {
                            fn_800A26D0(e);
                        }
                        e->state830 = 0;
                        if (e->transform.position.y > e->referenceY + 20.0f && e->state7E7 == 0) {
                            e->state7E7 |= 1;
                        }
                        if (e->transform.position.y > e->referenceY + 20.0f && e->state7E7 == 0) {
                            fn_800FE8C0(e, 1, 8);
                        } else if (e->value1042 != 0) {
                            fn_800FE8C0(e, 1, 0);
                        } else {
                            fn_800FE8D8(e, 1, 1, 1, 0);
                        }
                    }
                } else {
                    e->state92 = 2;
                    e->value7D3++;
                }
            }
        }
        break;
    }
}

/* A state machine built like fn_800528A8's: turns to 0 or PI, whichever half rotation.y is in, and sets
   its speeds (0), then moves with fn_800FE808, adding to value7EC while that is above 0, until the entity is
   at or below referenceY with state7E7 clear, where it leaves through fn_800FE8C0 or fn_800FE8D8 (1). */
void fn_800526C4(GameEntity *e) {
    f32 step = GAME->value52484;
    int variant = e->flags98 & 7;

    switch (e->state92) {
    case 0:
        fn_800E348C(e, 3, variant, 0, 3);
        e->state7E7 = 1;
        if (e->transform.rotation.y < PI / 2) {
            e->transform.rotation.y = 0.0f;
        } else {
            e->transform.rotation.y = PI;
        }
        e->value7EC = 12.0f;
        e->speed7F0 = 8.0f;
        e->flags7E8 = 0x80000100;
        if (e->transform.rotation.y <= PI / 2) {
            e->flags7E8 = 0x82000100;
        } else {
            e->flags7E8 = 0x81000100;
        }
        e->state92++;
    case 1:
        fn_800E36CC(e);
        fn_800FE808(e, e->speed7F0 * step, e->transform.rotation.y);
        if (e->value7EC > 0.0f) {
            e->value7EC += step * 1.4f;
        }
        if (e->transform.position.y <= e->referenceY && e->state7E7 == 0) {
            if (e->transform.position.y > e->referenceY + 20.0f && e->state7E7 == 0) {
                e->state7E7 |= 1;
            }
            if (e->transform.position.y > e->referenceY + 20.0f && e->state7E7 == 0) {
                fn_800FE8C0(e, 1, 8);
            } else if (e->value1042 != 0) {
                fn_800FE8C0(e, 1, 0);
            } else {
                fn_800FE8D8(e, 1, 1, 1, 0);
            }
        }
        break;
    }
}
