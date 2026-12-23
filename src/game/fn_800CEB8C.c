#include "game.h"

typedef struct WeightState {
    u8 pad0[8];
    s32 kind8;
    s16 indexC;
    u8 padE[2];
    s32 flags10;
} WeightState;

typedef struct WeightBounds {
    u8 pad0[8];
    f32 value8;
    u8 padC[0x20 - 0xC];
    f32 value20;
} WeightBounds;

typedef struct WeightObject {
    u8 pad0[0x40];
    GameVec3 position;
    u8 pad4C[0x58 - 0x4C];
    GameVec3 velocity;
    GameVec3 acceleration;
    f32 value70;
    u8 pad74[0x90 - 0x74];
    GameVec3 value90;
    u8 pad9C[0xA4 - 0x9C];
    u8 stateA4;
    u8 stateA5;
    u8 padA6[0xB4 - 0xA6];
    f32 valueB4;
    u8 padB8[0xC4 - 0xB8];
    f32 valueC4;
    u8 padC8[0xCA - 0xC8];
    u8 valueCA;
    u8 padCB[0xD0 - 0xCB];
    u32 flagsD0;
    u8 padD4[0xD7 - 0xD4];
    u8 valueD7;
    u8 padD8[0x104 - 0xD8];
    f32 value104;
    u8 pad108[0x10C - 0x108];
    u32 flags10C;
    u8 pad110[0x114 - 0x110];
    WeightState work;
    u8 pad128[0x24D - 0x128];
    u8 value24D;
    u8 pad24E[2];
    f32 value250;
    f32 value254;
    u8 pad258[0x27C - 0x258];
    GameVec3 position27C;
    u8 pad288[0x300 - 0x288];
    WeightBounds bounds;
    u8 pad324[0x364 - 0x324];
    f32 value364;
} WeightObject;

/* The parts of lbl_803381B0 used here. */
typedef struct WeightGame {
    u8 pad0[0x7AC];
    s16 total7AC[(0x9D0 - 0x7AC) / 2]; /* indexed by byte 0xC8D */
    s32 total9D0;
    u8 pad9D4[4];
    u32 taken9D8[4][4]; /* one bit per WeightState.indexC */
    u8 padA18[0xA70 - 0xA18];
    u32 flagsA70;
    u32 flagsA74;
    u8 padA78[0xC8C - 0xA78];
    union {
        s32 word;
        s8 bytes[4];
    } modeC8C;
    u8 padC90[0x52478 - 0xC90];
    f32 value52478;
} WeightGame;

/* A node of the list at 0x84 of an entity, linked through 0x84 (fn_8019D610). */
typedef struct ModelNode {
    u8 pad0[0xA0];
    GameVec3 positionA0;
} ModelNode;

/* The parts used here of lbl_802C6280 and of the entities fn_800EA708 finds. */
typedef struct WeightPlayer {
    u8 pad0[0x60];
    GameVec3 position60;
    u8 pad6C[0x84 - 0x6C];
    ModelNode *node84;
    u8 pad88[0x1A0 - 0x88];
    f32 value1A0;
} WeightPlayer;

void PSVECScale(GameVec3 *in, GameVec3 *out, f32 scale);
void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *out);
f32 sqrtf(f32 x);
void fn_8000783C(GameVec3 *position, GameVec3 *other);
f32 fn_80007970(f32 a, f32 b);
s32 fn_800C4C4C(WeightObject *o);
void fn_800C49D4(WeightObject *o);
s32 fn_800CF254(WeightObject *o, WeightPlayer *player);
void fn_800CF2D0(WeightObject *o);
void fn_800DD838(WeightObject *o);
f32 fn_800E90A4(const GameVec3 *a, const GameVec3 *b);
void fn_800EA3D0(GameVec3 *input, GameVec3 *output);
s32 fn_800EAC14(GameVec3 *position, f32 distance);
s32 fn_80129D10(s32, s32);
void fn_8019CAC0(WeightObject *o);
extern void (*lbl_802211B8[])(WeightObject *o);

#define GAME ((WeightGame *)lbl_803381B0)
#define PLAYER ((WeightPlayer *)&lbl_802C6280)

void fn_800CEB8C(WeightObject *o) {
    WeightState *work = &o->work;
    WeightBounds *bounds = &o->bounds;
    GameVec3 scaled;
    f32 step = lbl_803381B0->value52484;
    s32 result;

    if (lbl_803381B0->flagsA70 & 0x08000000) {
        o->flagsD0 |= 0x1000;
        return;
    }
    o->flagsD0 &= ~0x1000;
    if (fn_800EAC14(&o->position27C, 1200.0f) != 0) {
        return;
    }
    if (work->flags10 & 0x40000000) {
        f32 floor;

        PSVECScale(&o->velocity, &scaled, step);
        PSVECAdd(&o->position, &scaled, &o->position);
        PSVECScale(&o->acceleration, &scaled, step);
        PSVECAdd(&o->velocity, &scaled, &o->velocity);
        o->velocity.y += o->value70 * step;
        floor = o->value364 - (bounds->value8 - bounds->value20);
        if (o->position.y < floor) {
            o->position.y = floor;
            work->flags10 &= ~0x40000000;
        }
    }
    o->position.x -= 5.0f;
    if (o->position.x <= 0.0f) {
        o->position.x = 0.0f;
    }
    lbl_802211B8[o->stateA4](o);
    result = fn_800C4C4C(o);
    if (result == 1) {
        o->flagsD0 |= 1;
    }
    if (result == 2) {
        if (o->flagsD0 & 0x8000) {
            o->flagsD0 |= 1;
        }
        if (o->value254 != 0.0f) {
            o->value250 += lbl_803381B0->value52478;
            if (o->value250 >= o->value254) {
                o->value250 = lbl_803381B0->frameCount % (u32)o->value254;
                o->value104 = 0.0f;
                o->valueD7 = o->value24D;
            }
        }
    }
    if ((*(s32 *)((u8 *)lbl_803381B0 + 0xC8C) & 0xFFFF0000) == 0x03010000) {
        if (*(u32 *)((u8 *)lbl_803381B0 + 0x128) & 0x40000000) {
            if (!(work->flags10 & 0x20000000)) {
                work->flags10 |= 0x20000000;
                o->position.y = 0.0f - (o->position.y + 50.0f);
            }
        }
        if (!(*(u32 *)((u8 *)lbl_803381B0 + 0x128) & 0x40000000)) {
            if (work->flags10 & 0x20000000) {
                work->flags10 &= ~0x20000000;
                o->position.y = 0.0f - (o->position.y + 50.0f);
            }
        }
    }
    if (work->flags10 & 0x80000000) {
        fn_8019CAC0(o);
    }
}

void fn_800CEE88(WeightObject *o) {
    WeightState *work = &o->work;

    fn_800C49D4(o);
    o->value254 = 30.0f;
    if (o->valueCA == 2) {
        o->flagsD0 |= 0x20000;
        fn_800DD838(o);
    }
    if (work->kind8 == 1) {
        o->value90.x = 1.5f;
        o->value90.y = 1.5f;
        o->value90.z = 1.0f;
    }
    if (work->kind8 == 2) {
        o->value90.x = 2.0f;
        o->value90.y = 2.0f;
        o->value90.z = 1.0f;
    }
    o->stateA4 = 1;
}

void fn_800CEF3C(WeightObject *o) {
    GameEntity *files[256];
    s32 i;
    s32 count;
    if (fn_800CF254(o, PLAYER) != 0)
        return;
    count = fn_800EA708(files, 0x20003, 0x80);
    for (i = 0; i < count; i = (s16)(i + 1)) {
        u8 *file = (u8 *)files[i];
        u8 field;
        if (file[0x97] != 3)
            continue;
        if (file[0x90] != 2)
            continue;
        field = file[0x91] - 4;
        if (field > 2)
            continue;
        if (fn_800CF254(o, (WeightPlayer *)file) != 0)
            return;
    }
}

void fn_800CEFF0(void) {
}

/* Entry 3 of lbl_802211B8. Step 0 moves the object towards lbl_802C6280; within 50 units it adds 1, 5 or 10
 * to the totals and sets the object's bit in taken9D8. Step 1 raises the object while valueB4 decays, then sets
 * the flag on which fn_800CEB8C calls fn_8019CAC0. */
void fn_800CEFF4(WeightObject *o) {
    WeightState *work = &o->work;
    WeightPlayer *player = PLAYER;
    WeightGame *game = GAME;
    GameVec3 delta;
    s8 area = game->modeC8C.bytes[1];

    if ((game->modeC8C.word & 0xFFFF0000) == 0x03030000) {
        area = 0;
    }
    switch (o->stateA5) {
    case 0:
        if (game->flagsA70 & 0x4000) {
            break;
        }
        if (sqrtf(fn_800E90A4(&o->position27C, &player->node84->positionA0)) < 50.0f) {
            s16 amount = 1;

            if (work->kind8 == 1) {
                amount = 5;
            }
            if (work->kind8 == 2) {
                amount = 10;
            }
            GAME->total9D0 += amount;
            game->total7AC[GAME->modeC8C.bytes[1]] += amount;
            if (work->indexC != -1) {
                GAME->taken9D8[area][work->indexC >> 5] |= 0x80000000 >> (work->indexC & 31);
            }
            fn_80129D10(0, 0x56);
            o->valueB4 = 255.0f;
            o->flags10C = 0x01040500;
            o->valueC4 = 0.96f;
            o->stateA5++;
        } else {
            GameVec3 target = player->position60;

            fn_8000783C(&target, NULL);
            target.y += player->node84->positionA0.y - player->value1A0;
            delta.x = target.x - o->position.x;
            delta.y = target.y - o->position.y;
            delta.z = fn_80007970(target.z, o->position.z);
            fn_800EA3D0(&delta, &delta);
            PSVECScale(&delta, &delta, GAME->value52478 * 20.0f);
            PSVECAdd(&delta, &o->position, &o->position);
        }
        break;
    case 1:
        o->valueB4 *= o->valueC4;
        o->position.y += 3.0f;
        if (o->valueB4 < 1.0f) {
            work->flags10 |= 0x80000000;
        }
        break;
    }
}

/* Starts state 3 (fn_800CEFF4) and returns 1 when the first model node of `player` (its 0x84) is within 80 units of
 * the object, or when bit 0x20000000 of flagsA74 is set and valueCA is 1. `player` may be another entity
 * (fn_800CEF3C). */
s32 fn_800CF254(WeightObject *o, WeightPlayer *player) {
    if (sqrtf(fn_800E90A4(&o->position27C, &player->node84->positionA0)) < 80.0f
        || ((GAME->flagsA74 & 0x20000000) && o->valueCA == 1)) {
        fn_800CF2D0(o);
        return 1;
    }
    return 0;
}
