#include "game.h"
#include "game_math.h"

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

typedef struct {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 pad90[0x98 - 0x90];
    u16 index98;
    u8 pad9A[0x780 - 0x9A];
    void *value780;
} Actor;

/* A position and two offsets from its y. */
typedef struct {
    GameVec3 position;
    f32 offsetC;
    f32 offset10;
} SpawnPoint;

/* The object of fn_800D3634.c. */
typedef struct {
    u8 pad0[0x90];
    u8 value90;
    u8 pad91[0x98 - 0x91];
    u16 bit98; /* index into the game's bitsC58 */
    u8 pad9A[0xB6 - 0x9A];
    s16 valueB6;
    u8 padB8[0xE8 - 0xB8];
    s16 kindsE8[4]; /* indexed by difficulty */
    s16 countsF0[4]; /* indexed by difficulty */
    SpawnPoint pointF8;
    SpawnPoint point10C;
} Object;

/* The Game fields used here. */
typedef struct {
    u8 pad0[0xF1];
    s8 difficulty;
    u8 padF2[0xAF8 - 0xF2];
    s32 actorAF8;
    s32 actorAFC;
    u8 padB00[0xC58 - 0xB00];
    u32 bitsC58[2]; /* bit 0 is the top bit of the first word */
} GameBits;

#define GAME ((GameBits *)lbl_803381B0)
#define BIT_SET(array, n) ((array)[(n) >> 5] |= 0x80000000 >> ((n) & 0x1F))

Actor *fn_800F47C8(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32);
void *fn_800DD9A0(Actor *, void *);
void *fn_8000583C(u32, f32, f32, f32, f32, f32);
s32 fn_800D62E0(s32 kind, s32 count);

/* Spawns an actor of type 0x5A 1500 above each of the two points, skipping one whose z is 0, and stores their
   indices in the game's actorAF8 (point10C) and actorAFC (pointF8). If valueB6 is 0, passes the kind and count for
   the current difficulty to fn_800D62E0. Then sets the object's bit in the game's bitsC58 and its value90 to 1. */
void fn_800D395C(Object *object)
{
    HitTable table = {
        -1, { 0.0f, 0.0f, 100.0f }, 0.0f, 0.0f, 0.0f, { 100.0f, 10000.0f, 0.0f }, 1, { 1, 4, 255, 0 }, { 10, 0, 0, 0 }, 0,
    };
    Actor *actor;

    if (object->point10C.position.z != 0.0f) {
        actor = fn_800F47C8(-1, 0x40003, 0x5A, 0, 0xFF, 0.0f, object->point10C.position.x,
                            object->point10C.position.y + 1500.0f, object->point10C.position.z, 0x202, 0);
        if (actor != NULL) {
            fn_800DD9A0(actor, &table);
            actor->flags8C |= 0x18040;
            actor->value780 = fn_8000583C(0x40000000, object->point10C.position.z - 200.0f, 1000.0f, 1000.0f,
                                          object->point10C.position.y + object->point10C.offsetC,
                                          object->point10C.position.y + object->point10C.offset10);
            GAME->actorAF8 = actor->index98;
        }
    }
    if (object->pointF8.position.z != 0.0f) {
        actor = fn_800F47C8(-1, 0x40003, 0x5A, 0, 0xFF, GAME_PI, object->pointF8.position.x,
                            object->pointF8.position.y + 1500.0f, object->pointF8.position.z, 0x202, 0);
        if (actor != NULL) {
            fn_800DD9A0(actor, &table);
            actor->flags8C |= 0x18040;
            actor->value780 = fn_8000583C(0x80000000, object->pointF8.position.z + 200.0f, 1000.0f, 1000.0f,
                                          object->pointF8.position.y + object->pointF8.offsetC,
                                          object->pointF8.position.y + object->pointF8.offset10);
            GAME->actorAFC = actor->index98;
        }
    }
    if (object->valueB6 == 0) {
        fn_800D62E0(object->kindsE8[GAME->difficulty], object->countsF0[GAME->difficulty]);
    }
    BIT_SET(GAME->bitsC58, object->bit98);
    object->value90 = 1;
}
