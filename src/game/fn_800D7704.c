#include "game.h"
#include "game_math.h"

typedef struct {
    u8 pad0[5];
    u8 value5;
} Link304;

/* The object fn_800F47C8 returns. */
typedef struct {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 pad90[0x98 - 0x90];
    u16 index98;
    u8 pad9A[0x304 - 0x9A];
    Link304 *link304;
    u8 pad308[0x780 - 0x308];
    void *value780;
} Actor;

/* The 0x38-byte table fn_800DD9A0 takes. */
typedef struct {
    s32 id;
    GameVec3 offset;
    f32 value10;
    f32 value14;
    f32 value18;
    GameVec3 scale;
    u32 value28;
    u8 bytes2C[4];
    u8 bytes30[4];
    u32 value34;
} HitTable;

/* The Game fields used here. */
typedef struct {
    u8 pad0[0xC6C];
    s32 indexC6C;
    s32 indexC70;
} GameView;

#define GAME ((GameView *)lbl_803381B0)

Actor *fn_800F47C8(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32);
void fn_800DD9A0(Actor *, void *);
void *fn_8000583C(u32, f32, f32, f32, f32, f32);

/* Spawns an actor at each of the two positions, skipping one whose z is 0, and stores their indices in the Game at
   0xC70 (a) and 0xC6C (b). Bit 1 of an actor's flags picks type 0xFE instead of 0x5A, whose y is
   1500 higher; nonzero flags also give it an
   entry from fn_8000583C. */
void fn_800D7704(GameVec3 a, GameVec3 b, s32 flagsA, s32 flagsB) {
    HitTable table = {
        -1, {0.0f, 0.0f, 100.0f}, 0.0f, 0.0f, 0.0f, {100.0f, 10000.0f, 0.0f}, 1, {1, 4, 255, 0}, {10, 0, 0, 0}, 0,
    };
    Actor *actor;

    if (b.z != 0.0f) {
        if (flagsB & 2) {
            actor = fn_800F47C8(-1, 0x40003, 0xFE, 0, 0xFF, GAME_PI, b.x, b.y, b.z, 0x202, 0);
        } else {
            actor = fn_800F47C8(-1, 0x40003, 0x5A, 0, 0xFF, 0.0f, b.x, b.y + 1500.0f, b.z, 0x202, 0);
        }
        if (actor != NULL) {
            if (flagsB & 2) {
                table.offset.z = -100.0f;
            }
            fn_800DD9A0(actor, &table);
            actor->flags8C |= 0x18040;
            if (flagsB != 0) {
                actor->value780 = fn_8000583C(0x40000000, b.z - 200.0f, 1000.0f, 1000.0f, b.y + 30000.0f, b.y + -30000.0f);
            }
            GAME->indexC6C = actor->index98;
            if (actor->link304 != NULL) {
                actor->link304->value5 = 1;
            }
        }
    }
    if (a.z != 0.0f) {
        if (flagsA & 2) {
            actor = fn_800F47C8(-1, 0x40003, 0xFE, 0, 0xFF, 0.0f, a.x, a.y, a.z, 0x202, 0);
        } else {
            actor = fn_800F47C8(-1, 0x40003, 0x5A, 0, 0xFF, GAME_PI, a.x, a.y + 1500.0f, a.z, 0x202, 0);
        }
        if (actor != NULL) {
            if (flagsA & 2) {
                table.offset.z = -100.0f;
            }
            fn_800DD9A0(actor, &table);
            actor->flags8C |= 0x18040;
            if (flagsA != 0) {
                actor->value780 = fn_8000583C(0x80000000, a.z + 200.0f, 1000.0f, 1000.0f, a.y + 30000.0f, a.y + -30000.0f);
            }
            GAME->indexC70 = actor->index98;
            if (actor->link304 != NULL) {
                actor->link304->value5 = 1;
            }
        }
    }
}
