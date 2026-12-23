/* fn_80199B5C: a five-state step of the controller of fn_8019916C, keyed on its state92. 0 and 1: clear the
   pad words except two pressed bits, pass the entity fn_8009F844(0) returns to fn_800A23F8 and turn
   the player towards it; 0 counts the frames in which the player's part5E8.value100 is positive, 1 waits until
   it is nonzero. 2: calls fn_800E28FC on four frames and waits for the player's timerD4. 3: waits on
   timerA0. 4: moves state91 on once a pad button is held. */
#include "game.h"

/* Controller input words at lbl_8026E940. */
typedef struct {
    u8 pad0[0x10];
    u32 previous;
    u32 held;
    u32 pressed;
    u32 released;
    u32 repeat;
} PadState;

/* The controller's fields this function uses. */
typedef struct {
    u8 pad0[0x91];
    u8 state91;
    u8 state92;
    u8 pad93[0xA0 - 0x93];
    s16 timerA0;
    s16 countA2;
} Ctl;

/* The part of an entity at +0x5E8. */
typedef struct {
    u8 pad0[0x100];
    s16 value100;
} ActorPart;

/* The entity fields this function uses. */
typedef struct {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 kind90;
    u8 state91;
    u8 state92;
    u8 pad93[0xD4 - 0x93];
    s16 timerD4;
    u8 padD6[0x104 - 0xD6];
    f32 value104;
    u8 pad108[0x184 - 0x108];
    GameVec3 position184;
    u8 pad190[4];
    f32 angle194;
    u8 pad198[0x5E8 - 0x198];
    ActorPart part5E8;
    u8 pad6EA[0xFAC - 0x6EA];
    s16 valueFAC;
} Actor;
#define GAME lbl_803381B0
#define PLAYER ((Actor *)&lbl_802C6280)

extern PadState lbl_8026E940;

Actor *fn_8009F844(s32);
void fn_800FE8C0(Actor *, s32, s32);
s32 fn_800E348C(Actor *, s32, s32, s32, s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
void fn_800A23F8(Actor *, void (*)(Actor *, s32), s32, s32, f32);
f32 fn_800E9358(const GameVec3 *, const GameVec3 *, f32, f32);
void fn_80199E94(Actor *, s32);

void fn_80199B5C(Ctl *e) {
    PadState *pad = &lbl_8026E940;
    Actor *player = PLAYER;
    ActorPart *part = &player->part5E8;
    Actor *o = NULL;

    switch (e->state92) {
    case 0:
        pad->pressed &= 0xC00;
        pad->held = 0;
        pad->previous = 0;
        pad->released = 0;
        pad->repeat = 0;
        o = fn_8009F844(0);
        if (o != NULL) {
            o->valueFAC = 800;
            if (o->kind90 == 1) {
                fn_800FE8C0(o, 6, 0);
                fn_800E348C(o, 0, 0, 1, 5);
            }
            fn_800A23F8(o, fn_80199E94, 12000, 400, 3.0f);
            player->angle194 += fn_800E9358(&player->position184, &o->position184, player->angle194, 0.10471976f);
        }
        if (part->value100 > 0) {
            e->countA2++;
        }
        if (e->countA2 > 3) {
            /* As in the original, o can be NULL here. */
            fn_80199E94(o, 0x122);
            e->state92++;
        }
        break;
    case 1:
        pad->pressed &= 0xC00;
        pad->held = 0;
        pad->previous = 0;
        pad->released = 0;
        pad->repeat = 0;
        o = fn_8009F844(0);
        if (o != NULL) {
            o->flags8C |= 0x8000;
            o->valueFAC = 800;
            if (!(o->kind90 == 1 && o->state91 == 10)) {
                fn_800FE8C0(o, 1, 10);
            }
            fn_800A23F8(o, fn_80199E94, 12000, 200, 3.0f);
            player->angle194 += fn_800E9358(&player->position184, &o->position184, player->angle194, 0.10471976f);
        }
        if (player->part5E8.value100 != 0) {
            fn_800FE8C0(player, 1, 11);
            player->value104 = 0.5f;
            e->timerA0 = 0;
            e->state92++;
        }
        break;
    case 2:
        e->timerA0++;
        if (e->timerA0 == 20 || e->timerA0 == 24 || e->timerA0 == 28 || e->timerA0 == 32) {
            fn_800E28FC(0x14000000, 0, -1, 4, 0);
        }
        if (player->state92 == 1 && player->timerD4 > 15) {
            GAME->flagsA80 |= 0x02800000;
            e->timerA0 = 40;
            e->state92++;
        }
        o = fn_8009F844(0);
        if (o != NULL && !(o->kind90 == 1 && o->state91 == 10)) {
            fn_800FE8C0(o, 1, 10);
        }
        break;
    case 3:
        if (--e->timerA0 < 0) {
            e->state92++;
        }
        break;
    case 4:
        if (pad->held != 0) {
            e->state91++;
        }
        break;
    }
}
