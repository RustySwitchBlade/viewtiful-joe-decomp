#include "game.h"

/* The 0x1270-byte entries of the game's entity list; only the fields used here are named. value64 and value68 are
   position.y and position.z, value6C to value74 the rotation (GameTransform in game_math.h). */
typedef struct Actor {
    u8 pad0[0x64];
    f32 value64;
    f32 value68;
    f32 value6C;
    f32 value70;
    f32 value74;
    u8 pad78[0x84 - 0x78];
    u32 id84;
    u8 pad88[0x8C - 0x88];
    u32 flags8C;
    u8 kind90;
    u8 state91;
    u8 pad92[2];
    u8 state94;
    u8 state95;
    u8 pad96[0xA2 - 0x96];
    s16 countA2;
    f32 timerA4;
    u8 padA8[4];
    f32 valueAC;
    f32 timerB0;
    u8 padB4[0x178 - 0xB4];
    u32 flags178;
    u8 pad17C[0x19C - 0x17C];
    GameVec3 vector19C;
    f32 value1A8;
    u8 pad1AC[0xA14 - 0x1AC];
    s32 flagsA14;
    u8 padA18[0x1270 - 0xA18];
} Actor;

/* A node of the list at Actor::id84, linked through 0x84. */
typedef struct ModelNode {
    u8 pad0[0xA0];
    GameVec3 positionA0;
} ModelNode;

/* The object fn_800C513C returns. */
typedef struct Effect {
    u8 pad0[0x44];
    f32 value44;
    f32 value48;
    u8 pad4C[0x58 - 0x4C];
    GameVec3 vector58;
    GameVec3 vector64;
    u8 pad70[0xB4 - 0x70];
    f32 valueB4;
    u8 padB8[0xC4 - 0xB8];
    f32 valueC4;
    u8 padC8[0xD0 - 0xC8];
    u32 flagsD0;
    s16 valueD4;
    u8 padD6[0x10C - 0xD6];
    u32 flags10C;
} Effect;

/* The 0x38-byte entry that fn_800DDA94 takes; only the fields used here have names. */
typedef struct Entry38 {
    s32 value0;
    GameVec3 position;
    GameVec3 vector10;
    f32 radius;
    f32 value20;
    f32 value24;
    u32 flags;
    u8 value2C;
    u8 value2D;
    u8 value2E;
    u8 value2F;
    u8 value30;
    u8 pad31[3];
    u32 value34;
} Entry38;

/* Words of Game that game.h does not name. */
typedef struct GameLists {
    u8 pad0[4];
    Actor *actors4;
    u8 pad8[0x38 - 8];
    u32 count38;
} GameLists;

#define GAME_LISTS ((GameLists *)lbl_803381B0)

void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *out);
void PSMTXRotRad(GameMatrix m, char axis, f32 rad);
void PSMTXMultVec(GameMatrix m, GameVec3 *in, GameVec3 *out);
void fn_80051888(Actor *);
void fn_800C0CB8(Actor *, GameVec3 *, GameVec3 *, u32);
f32 fn_800E90A4(const GameVec3 *a, const GameVec3 *b);
f32 sqrtf(f32);
void PSVECScale(GameVec3 *in, GameVec3 *out, f32 scale);
void PSVECSubtract(GameVec3 *a, GameVec3 *b, GameVec3 *out);
void fn_800DDA94(void *entity, Entry38 *entry, s32 count);
void fn_800EA3D0(GameVec3 *input, GameVec3 *output);
ModelNode *fn_8019D610(u32, s32);
Effect *fn_800C513C(s32, s32, GameVec3 *);
void fn_800C52FC(Effect *, u32, s32, s32, s32, f32, f32, f32, f32);
u32 fn_8019D630(void);
s32 fn_80129E1C(Actor *, s32, s32);
void fn_8012A094(s32, s16);

/*
 * Steps state91 (wait, grow valueAC to 0.6, hold, shrink back to 0), sets the rotation from
 * the direction in state95 (pairs of values: -y, +y, +z, -z), and while the top bit of flagsA14
 * is set calls fn_80051888 on list entries in range whose state94 is 13 and spawns two objects at a time.
 */
void fn_800C0560(Actor *e)
{
    GameMatrix m;
    GameVec3 v;
    GameVec3 pos;
    Actor *a;
    Effect *p;
    s16 i;
    s32 type;
    f32 dy;
    f32 dz = 0.0f; /* matching aid: this value is never read */
    f32 step = lbl_803381B0->value52484;

    switch (e->state91) {
    case 0:
        if (e->flags8C & 4) {
            e->value74 += 0.03926991f;
        }
        while (e->value74 >= GAME_PI) {
            e->value74 -= GAME_TAU;
        }
        while (e->value74 <= -GAME_PI) {
            e->value74 += GAME_TAU;
        }
        e->valueAC = 0.0f;
        e->timerA4 += step;
        if (e->timerA4 >= 40.0f) {
            e->timerA4 = 0.0f;
            e->state91++;
            e->flagsA14 ^= 0x80000000;
        }
        break;
    case 1:
        e->valueAC += step * 0.02f;
        if (e->valueAC >= 0.6f) {
            e->valueAC = 0.6f;
            e->state91++;
        }
        break;
    case 2:
        e->valueAC = 0.6f;
        e->timerA4 += step;
        if (e->timerA4 >= 40.0f) {
            e->timerA4 = 0.0f;
            e->state91++;
        }
        break;
    case 3:
        e->valueAC -= step * 0.02f;
        if (e->valueAC <= 0.0f) {
            e->valueAC = 0.0f;
            e->state91 = 0;
        }
        break;
    }

    switch (e->state95) {
    case 0:
    case 1:
        break;
    case 2:
    case 3:
        e->value6C = GAME_PI;
        e->flags178 |= 0x8000000;
        break;
    case 4:
    case 5:
        e->value6C = -1.5707964f;
        e->value70 = 1.5707964f;
        e->flags178 |= 0x8000000;
        break;
    case 6:
    case 7:
        e->value6C = 1.5707964f;
        e->value70 = -1.5707964f;
        e->flags178 |= 0x8000000;
        break;
    }

    if (e->flagsA14 < 0) {
        switch (e->state95) {
        case 0:
        case 1:
            v.x = 0.0f;
            v.y = -(e->valueAC * 550.0f);
            v.z = 0.0f;
            break;
        case 2:
        case 3:
            v.x = 0.0f;
            v.y = e->valueAC * 550.0f;
            v.z = 0.0f;
            break;
        case 4:
        case 5:
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = e->valueAC * 550.0f;
            break;
        case 6:
        case 7:
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = -(e->valueAC * 550.0f);
            break;
        }
        /* As in the original, v is still unset here if state95 is above 7. */
        PSVECAdd(&e->vector19C, &v, &v);
        fn_800C0CB8(e, &e->vector19C, &v, 0);
        for (a = GAME_LISTS->actors4; a < GAME_LISTS->actors4 + GAME_LISTS->count38; a++) {
            if ((a->flags8C & 3) == 3 && a->state94 == 13) {
                dy = e->value64 - fn_8019D610(a->id84, 3)->positionA0.y;
                if (dy < 0.0f) {
                    dy = -dy;
                }
                dz = e->value68 - a->value68;
                if (dz < 0.0f) {
                    dz = -dz;
                }
                if (e->value64 > a->value64 && dy < v.y && dz <= 35.0f) {
                    fn_80051888(a);
                }
            }
        }
        if (e->valueAC > 0.0f) {
            e->timerB0 += step;
            if (e->timerB0 >= 4.0f) {
                e->timerB0 = 0.0f;
                pos = e->vector19C;
                type = 0x3D1;
                if (e->state95 & 1) {
                    type = 0x37A;
                }
                for (i = 0; i < 2; i++) {
                    p = fn_800C513C(type, 0, &pos);
                    if (p) {
                        switch (e->state95) {
                        case 0:
                        case 1:
                            p->value44 -= 65.0f;
                            break;
                        case 2:
                        case 3:
                            p->value44 += 65.0f;
                            break;
                        case 4:
                        case 5:
                            p->value48 += 65.0f;
                            break;
                        case 6:
                        case 7:
                            p->value48 -= 65.0f;
                            break;
                        }
                        fn_800C52FC(p, 0x8000, 0xFD, 8, 5, 1.0f, e->valueAC * 4.0f, e->valueAC * 0.02f, 0.0f);
                        v.x = e->valueAC * 0.0f;
                        v.y = e->valueAC * 0.0f;
                        v.z = e->valueAC * -20.0f;
                        PSMTXRotRad(m, 'x', e->value1A8 - 1.5707964f);
                        PSMTXMultVec(m, &v, &v);
                        p->vector58 = v;
                        v.x = e->valueAC * 0.0f;
                        v.y = e->valueAC * 0.0f;
                        v.z = e->valueAC * 0.0f;
                        p->vector64 = v;
                        p->valueB4 = 128.0f;
                        p->valueC4 = 0.98f;
                        p->flagsD0 |= 0x100000;
                        p->flags10C = 0x1040100;
                        if (fn_8019D630() & 1) {
                            p->flagsD0 |= 4;
                        }
                        if (fn_8019D630() & 1) {
                            p->flagsD0 |= 2;
                        }
                        p->valueD4 = -1;
                    }
                }
                if (--e->countA2 <= 0) {
                    e->countA2 = 3;
                    fn_8012A094(fn_80129E1C(e, 0, 0), e->valueAC * 120.0f);
                }
            }
        }
    }
}

void fn_800C0C94(Actor *e)
{
    e->kind90 = 1;
}

void fn_800C0CA0(Actor *e)
{
    e->kind90 = 1;
}

void fn_800C0CAC(Actor *e)
{
    e->kind90 = 1;
}

/* Passes fn_800DDA94 an entry of radius 10 every 40 units on the line from start to end, at most 32 of them. */
void fn_800C0CB8(Actor *e, GameVec3 *start, GameVec3 *end, u32 flags)
{
    Entry38 entry = {
        -1, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, 10.0f, 0.0f, 0.0f, 0x801, 0, 0, 0xFE, 0, 10, {0, 0, 0}, 4
    };
    GameVec3 direction;
    GameVec3 position;
    f32 length;
    s16 i;

    switch (e->state95) {
    case 0:
    case 2:
    case 4:
    case 6:
        entry.flags |= 0x2000000;
        break;
    case 1:
    case 3:
    case 5:
    case 7:
        entry.value34 |= 0x80;
        break;
    }
    length = sqrtf(fn_800E90A4(end, start));
    PSVECSubtract(end, start, &direction);
    fn_800EA3D0(&direction, &direction);
    for (i = 0; i < 32; i++) {
        PSVECScale(&direction, &position, i * 20.0f * 2.0f);
        PSVECAdd(start, &position, &position);
        if (sqrtf(fn_800E90A4(&position, start)) >= length) continue;
        entry.position = position;
        entry.flags |= flags;
        fn_800DDA94(e, &entry, 1);
    }
}
