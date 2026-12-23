#include "game.h"

/* The entity fields this function uses. */
typedef struct {
    u8 pad0[0x78];
    GameVec3 vector78;
    u8 pad84[0x9C - 0x84];
    s16 value9C;
    s16 value9E;
    u8 padA0[0xA4 - 0xA0];
    f32 valueA4;
    u8 padA8[0x174 - 0xA8];
    u32 flags174;
    u8 pad178[0x188 - 0x178];
    f32 value188;
    u8 pad18C[0x2D4 - 0x18C];
    f32 value2D4;
    u8 pad2D8[0x7AC - 0x2D8];
    GameVec3 vector7AC;
    GameVec3 vector7B8;
    u8 pad7C4[0x7EC - 0x7C4];
    f32 value7EC;
    f32 value7F0;
    u8 pad7F4[0x9D4 - 0x7F4];
    f32 value9D4;
    f32 value9D8;
    u8 pad9DC[0x9E0 - 0x9DC];
    f32 value9E0;
    u8 pad9E4[0xA14 - 0x9E4];
    u32 flagsA14;
} Actor;

typedef struct {
    u8 pad0[0x91];
    u8 state91;
    u8 pad92[0xA4 - 0x92];
    f32 timerA4;
    u8 padA8[0xD8 - 0xA8];
    Actor *actorD8;
} StageCtl;

void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_800050EC(s32, s32, s32);
Actor *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
Actor *fn_8009F844(s32);
s32 fn_800E348C(Actor *, s32, s32, s32, s32);
void fn_800FE8C0(void *, s32, s32);
void fn_800FE8D8(Actor *, s32, s32, s32, s32);

/* A state machine on state91: calls fn_80004FF8, waits for timerA4 to run out, creates actorD8 and sets up the entity
   fn_8009F844(0x51) returns, then takes actorD8 through three calls and waits for bit 0x10000 of its flags174. */
void fn_8015DB74(StageCtl *e) {
    GameVec3 vector7AC = { 0.0f, 0.0f, 3265.0f };
    GameVec3 vector7B8 = { 0.0f, 0.0f, 6.2831855f };
    GameRecord2C *record = lbl_803381B0->records18;
    Actor *actor = e->actorD8;
    Actor *other;

    switch (e->state91) {
    case 0:
        fn_800050EC(0, 0, 1);
        fn_80004FF8(-3.0f, -51.38f, 638.0f, -0.35f, 9.98f, 330.0f);
        e->timerA4 = 30.0f;
        e->state91++;
        break;
    case 1:
        e->timerA4 -= 1.0f;
        if (e->timerA4 < 0.0f && actor == NULL) {
            e->actorD8 = fn_8009F3C4(-1, 0x6B707, 0xB, 0, 0xFF, 3.1415927f, 0.0f, -430.0f, 5000.0f, 0x2100201, 0xFF, 0);
            if (e->actorD8 != NULL) {
                other = fn_8009F844(0x51);
                if (other != NULL) {
                    other->vector78.x = other->vector78.y = other->vector78.z = 0.5f;
                    other->value9D4 = -100.0f;
                    other->value9D8 = 50.0f;
                    other->value9E0 = 75.0f;
                    other->valueA4 = 1.0f;
                    other->value9C = 0;
                    other->value9E = -1;
                    other->vector7AC = vector7AC;
                    other->vector7B8 = vector7B8;
                    other->flagsA14 |= 0x800000;
                }
                actor = e->actorD8;
                e->timerA4 = 20.0f;
                e->state91++;
                fn_800FE8D8(actor, 1, 2, 4, 0);
                record->value18 = -1.4f;
            }
        }
        break;
    case 2:
        actor->value7EC = 21.5f;
        actor->value7F0 = 5.0f;
        e->state91++;
        break;
    case 3:
        if (actor->value188 == actor->value2D4) {
            fn_800FE8C0(actor, 6, 0);
            e->state91++;
        }
        break;
    case 4:
        fn_800E348C(actor, 0x27, 0, 0, 6);
        e->state91++;
        break;
    case 5:
        if (actor->flags174 & 0x10000) {
            e->state91++;
            fn_800FE8C0(e, 2, 0);
        }
        break;
    }
}
