#include "game.h"

/* The entity fields this function touches, by offset. */
typedef struct Actor {
    u8 pad0[0x104];
    f32 value104;
    u8 pad108[0x174 - 0x108];
    u32 flags174;
    u8 pad178[0x17C - 0x178];
    u32 flags17C;
    u8 pad180[0x19C - 0x180];
    GameVec3 position19C;
    u8 pad1A8[0x2C4 - 0x1A8];
    u32 flags2C4;
} Actor;

typedef struct Scene {
    u8 pad0[0x91];
    u8 state91;
    u8 pad92[0xA0 - 0x92];
    u16 timerA0;
    u8 padA2[0xCC - 0xA2];
    u8 stateCC;
    u8 padCD[0x1A0 - 0xCD];
    s16 count1A0;
    s16 value1A2;
    u8 pad1A4[0x1AA - 0x1A4];
    s16 value1AA;
} Scene;

/* The block at Game+0xDF20: a flag word and a position. */
typedef struct {
    u32 flags;
    GameVec3 position;
} Marker;

typedef struct {
    u8 pad0[0xDF20];
    Marker markerDF20;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_800050EC(s32, s32, s32);
void fn_80005108(s32, s32);
Actor *fn_8009F844(s32);
s32 fn_800A42C4(Actor *, s32, s32, s32, s32);
void fn_8012A0E4(s32, s32);
void fn_8012A1C0(s32);
s32 fn_8012A200(s32);
void fn_8018B2E8(s32, s32);
void fn_8019D768(GameVec3, GameVec3 *);

/* A scene's state machine on stateCC, 0 to 10; most steps wait for timerA0 to run out or for the actor
   fn_8009F844(6) returns, and state 10 increments state91. States 8 and 9 also have
   fn_8019D768 project a point 80 above that actor's position19C to the screen, into markerDF20. */
void fn_80140758(Scene *e) {
    Marker *marker = &GAME_WORDS->markerDF20;
    GameRecord2C *record = lbl_803381B0->records18;
    GameVec3 pos;
    Actor *actor;

    switch (e->stateCC) {
    case 0:
        if (fn_8009F844(6) != NULL) {
            fn_8018B2E8(0x400, 0x104);
            e->timerA0 = 0xFA;
            e->stateCC++;
        }
        break;
    case 1:
        if ((s16)--e->timerA0 < 0) {
            fn_8018B2E8(0x401, 0x12C);
            e->timerA0 = 0x8C;
            e->stateCC++;
        }
        break;
    case 2:
        if ((s16)--e->timerA0 < 0) {
            e->timerA0 = 0xA0;
            e->stateCC++;
        }
        break;
    case 3:
        if ((s16)--e->timerA0 < 0) {
            fn_8018B2E8(0x402, 0x8C);
            e->timerA0 = 0x82;
            e->stateCC++;
        }
        break;
    case 4:
        e->stateCC++;
        break;
    case 5:
        e->timerA0--;
        actor = fn_8009F844(6);
        if (actor != NULL) {
            fn_8012A1C0(0);
            actor->flags17C &= ~0x1000000;
            actor->flags17C |= 0xC00000;
            actor->flags17C &= ~0x200000;
            fn_800A42C4(actor, 0x2C, 0, 0, 5);
            actor->value104 = 0.25f;
            e->stateCC++;
        }
        break;
    case 6:
        if (fn_8012A200(0)) {
            fn_8012A0E4(0, 6);
            e->value1A2 = 1;
            e->stateCC++;
        }
        break;
    case 7:
        e->timerA0--;
        actor = fn_8009F844(6);
        if (actor != NULL && (actor->flags174 & 0x10000)) {
            fn_800A42C4(actor, 0x80000005, 0, 0, 5);
            actor->value104 = 1.0f;
            actor->flags17C &= ~0x1000000;
            actor->flags17C |= 0x800000;
            actor->flags17C &= ~0x400000;
            actor->flags17C |= 0x200000;
            e->timerA0 = 0x14;
            e->stateCC++;
            record->value18 = 1.92f;
            e->count1A0 = 0;
            lbl_803381B0->flagsA98 |= 0x100;
            marker->flags |= 1;
            actor->flags2C4 |= 0x40000;
        }
        break;
    case 8:
        actor = fn_8009F844(6);
        if (actor != NULL) {
            if (++e->count1A0 > 0x14) {
                lbl_803381B0->flagsA98 &= ~0x400;
            }
            fn_800050EC(0, 0, 1);
            fn_80004FF8(2762.0f, 80.0f, 4523.0f, 0.01f, 5.79f, 190.0f);
            lbl_803381B0->flagsA78 |= 0x8000000;
            lbl_803381B0->value1C00 = lbl_803381B0->value1BFC = 0.2f;
            pos = actor->position19C;
            pos.y += 80.0f;
            fn_8019D768(pos, &marker->position);
            if ((actor->flags174 & 0x10000) && (s16)--e->timerA0 < 0) {
                fn_800A42C4(actor, 0x2D, 0, 0, 0xF);
                actor->value104 = 1.0f;
                e->timerA0 = 0x5A;
                e->stateCC++;
            }
        }
        break;
    case 9:
        actor = fn_8009F844(6);
        if (actor != NULL) {
            fn_80004FF8(2701.0f, 50.0f, 4555.0f, 0.25f, 5.2f, 120.0f);
            lbl_803381B0->flagsA78 |= 0x8000000;
            lbl_803381B0->value1C00 = lbl_803381B0->value1BFC = 0.2f;
            pos = actor->position19C;
            pos.y += 80.0f;
            fn_8019D768(pos, &marker->position);
            record->value18 -= 0.05f;
            if (record->value18 <= 0.8f) {
                record->value18 = 0.8f;
            }
        }
        if ((s16)--e->timerA0 < 0) {
            actor = fn_8009F844(6);
            if (actor != NULL) {
                fn_800A42C4(actor, 0x80000002, 0, 0x101, 0xF);
            }
            e->value1AA = 2;
            lbl_803381B0->flagsC5C |= 0x20000000;
            e->stateCC++;
            lbl_803381B0->flagsA98 &= ~0x100;
        }
        break;
    case 10:
        fn_80005108(0, 1);
        e->state91++;
        break;
    }
}
