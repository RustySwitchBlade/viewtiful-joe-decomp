#include "game.h"
#include "game_entity.h"

/* An object with a state byte and flag words; the one at Game+0xB00 has the same shape. */
typedef struct {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 pad90;
    u8 state91;
    u8 pad92[0x94 - 0x92];
    u8 kind94;
    u8 state95;
    u8 pad96[0x98 - 0x96];
    u16 bit98; /* index into the game's bit arrays */
    u8 pad9A[0xB7 - 0x9A];
    u8 valueB7;
    s32 fade;
    u32 flagsBC;
    u8 padC0[0xE2 - 0xC0];
    u16 bitE2; /* index into bitsAC0; 0x21 sets none */
    u8 padE4[0x100 - 0xE4];
    f32 value100;
    u8 pad104[0x114 - 0x104];
    f32 value114;
} Object;

/* One entry of the array at Game+8. */
typedef struct {
    u8 pad0[0x94];
    u8 kind94;
    u8 pad95[0x780 - 0x95];
    void *value780;
    u8 pad784[0xA88 - 0x784];
} Actor;

/* The main work struct's bit arrays (bit 0 is the top bit of the first word). */
typedef struct {
    u8 pad0[0x8];
    Actor *actors;
    u8 padC[0x144 - 0xC];
    u32 bits144[1];
    u32 bits148[(0x57C - 0x148) / 4];
    u8 value57C;
    u8 pad57D[0xA70 - 0x57D];
    u32 flagsA70;
    u8 padA74[0xAC0 - 0xA74];
    u32 bitsAC0[(0xAF0 - 0xAC0) / 4];
    u32 bitsAF0[1];
    u8 padAF4[0xAF6 - 0xAF4];
    u16 countAF6;
    s32 actorAF8;
    s32 actorAFC;
    Object objectB00;
    u8 padC18[0xC58 - 0xC18];
    u32 bitsC58[2];
    u32 bitsC60[6];
} GameBits;

#define GAME ((GameBits *)lbl_803381B0)
#define BIT_SET(array, n) ((array)[(n) >> 5] |= 0x80000000 >> ((n) & 0x1F))
#define BIT_CLEAR(array, n) ((array)[(n) >> 5] &= ~(0x80000000 >> ((n) & 0x1F)))
#define BIT_TEST(array, n) ((array)[(n) >> 5] & (0x80000000 >> ((n) & 0x1F)))

GameEntity *fn_800D6204(s32 id);
s32 fn_800D61AC(void);
s32 fn_800D6264(s32 threshold);
void fn_800E2A5C(s32);
void fn_8019CD98(void *);
void fn_8019C7CC(void *);

/* Clears the object's low two flag bits, updates its bits in the game's bit arrays, calls fn_8019C7CC on
   the actor at actorAF8 if value114 is not 0 and on the one at actorAFC if value100 is not 0, each only if
   it has kind 0x5A, and, unless state95 is 1, takes 1 off countAF6, stopping at 0. */
void fn_800D3634(Object *object)
{
    Object *target = &GAME->objectB00;
    GameEntity *first = fn_800D6204(0x11);
    GameEntity *second = fn_800D6204(0x12);
    GameEntity *third = fn_800D6204(0x13);
    Actor *actorA = &GAME->actors[GAME->actorAF8];
    Actor *actorB = &GAME->actors[GAME->actorAFC];
    s16 i;

    if ((target->flags8C & 3) == 3) {
        BIT_CLEAR(GAME->bitsC58, object->bit98);
        if (!(GAME->flagsA70 & 2)) {
            BIT_SET(GAME->bits144, object->bit98);
        }
        object->flagsBC |= 2;
        object->flags8C &= ~3;
    } else {
        if (object->state91 <= 5) {
            fn_800E2A5C(object->fade);
        }
        if (object->bitE2 != 0x21) {
            BIT_SET(GAME->bitsAC0, object->bitE2);
        }
        BIT_CLEAR(GAME->bitsC58, object->bit98);
        fn_800D6264(object->valueB7);
        object->flagsBC |= 2;
        object->flags8C &= ~3;
        if (object->kind94 != 0x13) {
            if (fn_800D61AC() == 0 || ((first != NULL || second != NULL || third != NULL) && fn_800D61AC() == 1)) {
                BIT_SET(GAME->bits144, object->bit98);
                /* The body does not depend on i. */
                for (i = 0; i < 32; i++) {
                    if (BIT_TEST(GAME->bitsC60, object->bit98)) {
                        BIT_SET(GAME->bits144, object->bit98);
                    }
                }
                target->flags8C |= 3;
            } else {
                BIT_SET(GAME->bitsC60, object->bit98);
            }
        }
    }
    GAME->value57C = object->bit98;
    for (i = 0; i < 1; i++) {
        GAME->bits148[i] = GAME->bitsAF0[i];
    }
    if (object->value114 != 0.0f && actorA->kind94 == 0x5A) {
        fn_8019CD98(actorA->value780);
        fn_8019C7CC(actorA);
    }
    if (object->value100 != 0.0f && actorB->kind94 == 0x5A) {
        fn_8019CD98(actorB->value780);
        fn_8019C7CC(actorB);
    }
    if (object->state95 != 1) {
        GAME->countAF6--;
        if (GAME->countAF6 & 0x8000) {
            GAME->countAF6 = 0;
        }
    }
}
