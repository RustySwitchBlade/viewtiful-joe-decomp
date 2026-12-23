#include "game.h"

#define GAME lbl_803381B0
#define GW ((GameWords *)lbl_803381B0)
#define PLAYER ((Actor *)&lbl_802C6280)

/* The object at the entity's 0x774; only its flag word is used here. */
typedef struct ActorObject {
    u8 pad0[0xD0];
    u32 flagsD0;
} ActorObject;

/* The entity fields this function touches, by offset. */
typedef struct Actor {
    GameTransform transform;
    u8 pad78[0x91 - 0x78];
    u8 state91;
    u8 state92;
    u8 pad93[0x9E - 0x93];
    s16 count9E;
    u8 padA0[0xD8 - 0xA0];
    struct Actor *actorD8;
    u8 padDC[0x104 - 0xDC];
    f32 value104;
    u8 pad108[0x178 - 0x108];
    u32 flags178;
    u8 pad17C[0x2C4 - 0x17C];
    u32 flags2C4;
    u8 pad2C8[0x774 - 0x2C8];
    ActorObject *object774;
    u8 pad778[0x7A8 - 0x778];
    u32 flags7A8;
    u8 pad7AC[0x7DC - 0x7AC];
    f32 timer7DC;
} Actor;

/* Words of Game that game.h does not name. */
typedef struct GameWords {
    u8 pad0[0xA88];
    u32 flagsA88;
    u8 padA8C[0x1AF8 - 0xA8C];
    f32 cameraTargetY1AF8;
    u8 pad1AFC[0x1B04 - 0x1AFC];
    f32 cameraPosY1B04;
} GameWords;

typedef struct PadState {
    u8 pad0[0x18];
    u32 pressed;
} PadState;

extern PadState lbl_8026E940;

void fn_80003480(void);
void fn_800050EC(s32, s32, s32);
void fn_80003FEC(void);
Actor *fn_8009F844(s32);
void fn_800A26D0(Actor *);
void fn_800A1B68(Actor *);
void fn_800FE8C0(Actor *, s32, s32);
void fn_801AF594(s32);
void fn_800D7704(GameVec3, GameVec3, s32, s32);
Actor *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void fn_800D79D8(void);

/* A three-state controller, keyed on its own state92. State 0 sets up the player and the entity fn_8009F844(0)
   returns, state 1 creates that entity if there is none, counts to 60 and then waits for a pad bit, state 2 changes
   game flags and moves state91 on. fn_80194320 calls it. */
void fn_80195060(Actor *e) {
    Actor *player = PLAYER;
    PadState *pad = &lbl_8026E940;
    GameVec3 vecB = { 0.0f, 0.0f, 2750.0f };
    GameVec3 vecA = { 0.0f, 0.0f, 2150.0f };
    Actor *o;

    switch (e->state92) {
    case 0:
        GW->flagsA88 |= 0x200000;
        fn_80003480();
        GW->cameraTargetY1AF8 = 100.0f;
        GW->cameraPosY1B04 = 100.0f;
        fn_800050EC(0, 2, 1);
        fn_80003FEC();
        fn_80003FEC();
        GAME->flagsA80 |= 0x10000000;
        o = fn_8009F844(0);
        if (o != NULL) {
            o->value104 = 1.0f;
            o->timer7DC = 0.0f;
            o->flags7A8 &= ~0x100;
            o->flags178 |= 0x10000;
            fn_800A26D0(o);
            fn_800A1B68(o);
            o->flags7A8 &= ~0x100;
            e->actorD8 = o;
            o->flags7A8 &= ~0x10;
            fn_800FE8C0(o, 1, 7);
        }
        fn_800FE8C0(player, 1, 0);
        player->value104 = 1.0f;
        fn_801AF594(6);
        GAME->flagsA80 &= ~0x20000000;
        fn_800D7704(vecA, vecB, 0, 0);
        GAME->flagsA98 &= ~0x100;
        GAME->flagsA70 |= 0x110;
        e->count9E = 0;
        e->state92++;
        break;
    case 1:
        o = fn_8009F844(0);
        if (o == NULL) {
            o = fn_8009F3C4(-1, 0x6B707, 0, 0, 0xFF, 3.14159274f, -300.0f, -120.0f, 2400.0f, 0x100111, 0xFF, 0);
            e->actorD8 = o;
            if (o != NULL) {
                o->flags2C4 |= 0x40000;
                o->flags178 |= 0x10000;
                o->object774->flagsD0 |= 0x1000;
            }
        } else {
            o->object774->flagsD0 |= 0x1000;
        }
        player->flags7A8 &= ~0x10;
        e->count9E++;
        if (e->count9E > 59) {
            if (pad->pressed & 0x10) {
                e->state92++;
            }
            e->count9E = 60;
        }
        break;
    case 2:
        GAME->flagsA70 &= ~0x100;
        GAME->flagsA80 &= ~0x10000000;
        GAME->flagsA80 |= 0x02800000;
        fn_800D79D8();
        e->state91++;
        break;
    }
}
