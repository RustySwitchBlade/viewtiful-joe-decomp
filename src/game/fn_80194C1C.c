#include "game.h"

#define GAME lbl_803381B0
#define PLAYER ((Actor *)&lbl_802C6280)

/* The entity fields this function touches, by offset. */
typedef struct Actor {
    GameTransform transform;
    u8 pad78[0x90 - 0x78];
    u8 kind90;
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
    u8 pad190[0x2D4 - 0x190];
    f32 referenceY;
    u8 pad2D8[0x796 - 0x2D8];
    u8 value796;
    u8 pad797[0x7DC - 0x797];
    f32 timer7DC;
    u8 pad7E0[0x7EC - 0x7E0];
    f32 value7EC;
    u8 pad7F0[0x10E4 - 0x7F0];
    u8 value10E4;
} Actor;

/* An eight-byte entry of lbl_8024A580, indexed by the entity's state93; the first two bytes (frame0, frame1) are the
   frame range fn_800FE6DC tests. */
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
} PadState;

extern PadState lbl_8026E940;
extern const GrabEntry lbl_8024A580[];

Actor *fn_8009F844(s32);
s32 fn_800FE6DC(Actor *, const GrabEntry *, u8);
s32 fn_800E348C(Actor *, s32, s32, s32, s32);
void fn_800A1780(Actor *, const GameVec3 *, f32);
void fn_800FE8C0(Actor *, s32, s32);
void fn_800FE8D8(Actor *, s32, s32, s32, s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
s32 fn_80129D10(s32, s32);

/* A seven-state controller, keyed on its own state92, that sets animations and fields of the player and of the
   entity fn_8009F844(0) returns. fn_80194320 calls it in its state 2. */
void fn_80194C1C(Actor *e) {
    Actor *player = PLAYER;
    PadState *pad = &lbl_8026E940;
    f32 dt = GAME->value52484;
    Actor *o;
    GameVec3 offset;
    f32 limit;

    switch (e->state92) {
    case 0:
        o = fn_8009F844(0);
        if (o != NULL && o->state92 > 2 && fn_800FE6DC(o, &lbl_8024A580[o->state93], o->value796) != 0) {
            GAME->flagsA80 |= 0x800000;
            e->state92++;
        }
        break;
    case 1:
        if (pad->held & 0x80008) {
            o = fn_8009F844(0);
            if (o != NULL) {
                GAME->flagsA80 &= ~0x800000;
                fn_800FE8C0(o, 6, 0);
                o->value104 = 0.025f;
                player->value104 = 0.25f;
                fn_800E348C(player, 7, 0, 0x10, 10);
                e->countA0 = 60;
                e->state92++;
                e->countCC++;
            }
        }
        break;
    case 2:
        player->value7EC += dt * 1.8499999f; /* the stored constant is one step below 1.85f */
        limit = player->referenceY + 25.0f;
        if (player->position184.y > limit) {
            player->position184.y = limit;
        }
        if (e->countA0 == 15) {
            fn_800E348C(player, 8, 0, 0, 10);
        }
        GAME->flagsA80 &= ~0x02000000;
        fn_800FE8C0(player, 6, 0);
        if (--e->countA0 < 0) {
            fn_800E348C(player, 9, 0, 0, 10);
            GAME->flagsA80 |= 0x02800000;
            e->countA0 = 100;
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
            if (player->value10E4 == 0) {
                fn_800E348C(player, 0x37, 0, 1, 10);
            } else {
                fn_800E348C(player, 0, 0, 1, 10);
            }
            e->state92++;
        }
        break;
    case 4:
        o = fn_8009F844(0);
        if (o != NULL) {
            GAME->flagsA80 &= ~0x800000;
            GAME->flagsA80 &= ~0x02000000;
            o->value104 = 1.0f;
            fn_800E348C(o, 0x39, 0, 0, 10);
            e->state92++;
        }
        /* fallthrough */
    case 5:
        o = fn_8009F844(0);
        if (o != NULL && o->valueD4 >= o->valueD6 - 1) {
            e->state92++;
        }
        break;
    case 6:
        o = fn_8009F844(0);
        if (o != NULL) {
            o->timer7DC = 480.0f;
            fn_800FE8C0(o, 1, 0);
            e->state91++;
            fn_800FE8D8(e, e->kind90, e->state91, 0, 0);
        }
        break;
    }
    if (e->state92 == 1 && --e->countA0 < 0) {
        o = fn_8009F844(0);
        if (o != NULL) {
            offset.x = 0.0f;
            offset.y = 30.0f;
            offset.z = -65.0f;
            fn_800A1780(o, &offset, 1.1f);
            e->countA0 = 140;
        }
    }
}
