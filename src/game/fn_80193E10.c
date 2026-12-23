#include "game.h"

#define ABS(x) ((x) < 0.0f ? -(x) : (x))
#define GAME lbl_803381B0
#define PLAYER ((Actor *)&lbl_802C6280)

/* The entity fields this function touches, by offset. */
typedef struct Actor {
    GameTransform transform;
    u8 pad78[0x91 - 0x78];
    u8 state91;
    u8 state92;
    u8 state93;
    u8 pad94[0xA0 - 0x94];
    s16 countA0;
    u8 padA2[0xCC - 0xA2];
    u8 countCC;
    u8 padCD[0xD4 - 0xCD];
    s16 valueD4;
    s16 valueD6;
    u8 padD8[0x104 - 0xD8];
    f32 value104;
    u8 pad108[0x184 - 0x108];
    GameVec3 position184;
    u8 pad190[0x194 - 0x190];
    f32 angle194;
    u8 pad198[0x796 - 0x198];
    u8 value796;
} Actor;

/* An eight-byte entry of lbl_8024A540, indexed by the entity's state93 and passed to fn_800FE6DC, which tests the
   animation frame against bytes 0 and 1. */
typedef struct GrabEntry {
    u8 frame0;
    u8 frame1;
    u8 move2;
    u8 byte3;
    u8 pad4;
    u8 sound5;
    u8 pad6;
    u8 sound7;
} GrabEntry;

typedef struct PadState {
    u8 pad0[0x14];
    u32 held;
    u32 pressed;
} PadState;

extern PadState lbl_8026E940;
extern const GrabEntry lbl_8024A540[];

Actor *fn_8009F844(s32);
void fn_80194208(Actor *, f32, f32);
s32 fn_800FE6DC(Actor *, const GrabEntry *, u8);
s32 fn_800E348C(Actor *, s32, s32, s32, s32);
void fn_800A1780(Actor *, const GameVec3 *, f32);
void fn_800FE8C0(Actor *, s32, s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
s32 fn_80129D10(s32, s32);
f32 fn_800E9358(const GameVec3 *, const GameVec3 *, f32, f32);

/* A five-state controller, keyed on its own state92, that sets animations and fields of the player and of the
   entity fn_8009F844(0) returns; it also adds fn_800E9358's step between the two positions to the player's
   angle194. fn_80193110 calls it in its state 3. */
void fn_80193E10(Actor *e) {
    Actor *player = PLAYER;
    PadState *pad = &lbl_8026E940;
    f32 dt = GAME->value52484;
    Actor *o;
    GameVec3 offset;
    f32 dist;

    switch (e->state92) {
    case 0:
        o = fn_8009F844(0);
        if (o != NULL) {
            dist = o->position184.z - player->position184.z;
            if (ABS(dist) > 150.0f) {
                fn_80194208(o, dt, o->angle194);
            }
            if (o->state92 > 2 && fn_800FE6DC(o, &lbl_8024A540[o->state93], o->value796) != 0) {
                GAME->flagsA80 |= 0x800000;
                e->state92++;
            }
        }
        break;
    case 1:
        if (pad->held & 0x40004) {
            o = fn_8009F844(0);
            if (o != NULL) {
                GAME->flagsA80 &= ~0x800000;
                fn_800FE8C0(o, 6, 0);
                o->value104 = 0.025f;
                player->value104 = 0.1f;
                fn_800E348C(o, 0x36, 0, 0x10, 1);
                fn_800FE8C0(player, 1, 0);
                pad->held = 0x40004;
                pad->pressed = 0x40004;
                e->countA0 = 60;
                e->state92++;
                e->countCC++;
            }
        }
        break;
    case 2:
        GAME->flagsA80 &= ~0x02000000;
        fn_800FE8C0(player, 6, 0);
        if (--e->countA0 < 0) {
            GAME->flagsA80 |= 0x800000;
            e->countA0 = 60;
            e->state92++;
        }
        if (e->countA0 == 10 || e->countA0 == 14 || e->countA0 == 6 || e->countA0 == 2) {
            if (e->countA0 == 10) {
                fn_80129D10(0, 0x86);
            }
            fn_800E28FC(0x14000000, 0, -1, 4, 0);
        }
        break;
    case 3:
        if (--e->countA0 < 0) {
            o = fn_8009F844(0);
            if (o != NULL) {
                GAME->flagsA80 &= ~0x800000;
                fn_800E348C(o, 0x36, 0, 0, 5);
                fn_800FE8C0(o, 6, 0);
                o->value104 = 1.0f;
                e->state92++;
            }
        }
        break;
    case 4:
        o = fn_8009F844(0);
        if (o != NULL && o->valueD4 >= o->valueD6 - 5) {
            e->state91++;
            GAME->flagsA80 |= 0x800000;
        }
        break;
    }
    if (e->state92 == 1 && --e->countA0 < 0) {
        o = fn_8009F844(0);
        if (o != NULL) {
            offset.x = 0.0f;
            offset.y = 80.0f;
            offset.z = -65.0f;
            fn_800A1780(o, &offset, 1.1f);
            e->countA0 = 140;
        }
    }
    o = fn_8009F844(0);
    if (o != NULL) {
        player->angle194 += fn_800E9358(&player->transform.position, &o->transform.position,
                                        player->transform.rotation.y, 0.10471976f);
    }
}
