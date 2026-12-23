#include "game.h"
#include "game_entity.h"

#define GAME lbl_803381B0
#define ABS(x) ((x) < 0.0f ? -(x) : (x))

/* The object fn_8006EDB0 updates and the ones it links to or spawns; only the fields used here. */
typedef struct LinkedObject {
    u8 pad0[0x40];
    GameVec3 position40;
    u8 pad4C[0x60 - 0x4C];
    GameVec3 position60;
    GameVec3 rotation6C;
    u8 pad78[0x84 - 0x78];
    u32 value84;
    u8 pad88[0x92 - 0x88];
    u8 state92;
    u8 pad93[0xAC - 0x93];
    f32 speedAC;
    f32 timerB0;
    u8 padB4[0xD4 - 0xB4];
    s16 valueD4;
    u8 padD6[0x222 - 0xD6];
    u16 type222;
    u8 pad224[0x304 - 0x224];
    s32 id304;
    u8 pad308[0x7B8 - 0x308];
    GameVec3 position7B8;
    u8 pad7C4[0x7EC - 0x7C4];
    f32 value7EC;
    u8 pad7F0[0x804 - 0x7F0];
    s32 sound804;
    s32 sound808;
    u8 pad80C[0x9DC - 0x80C];
    f32 timer9DC;
    u8 pad9E0[0xA14 - 0x9E0];
    u32 flagsA14;
    u8 padA18[0xFB8 - 0xA18];
    struct LinkedObject *linksFB8[14];
    u8 padFF0[0x1060 - 0xFF0];
    GameEntity *owner1060;
} LinkedObject;

int fn_80129E1C(LinkedObject *entity, int sound, int b);
LinkedObject *fn_800C503C(s32 type, s32 a, u32 b, s32 c);
void fn_8019CAC0(LinkedObject *object);
u32 fn_8019D630(void);
f32 fn_8019D704(void);
s32 fn_8018A114(GameVec3 *position, s32 index);
void fn_800E9730(s32 id, GameVec3 *delta, s32 mode, u32 flags);
void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *ab);
GameVec3 fn_8006F674(GameEntity *entity, GameVec3 offset, GameVec3 rotation);
void fn_8006F3B0(LinkedObject *object);
void fn_8006F670(LinkedObject *object);
void fn_8006F880(LinkedObject *object);

/* Frees the object in link slot 10 + i + j * 2 and clears the slot, if its type is 0x141-0x14D. */
static inline void freeLink(LinkedObject *e, s16 i, s16 j)
{
    s16 k;

    if (e->linksFB8[10 + i + j * 2] != NULL) {
        for (k = 0; k < 13; k++) {
            if (e->linksFB8[10 + i + j * 2]->type222 == 0x141 + k) {
                fn_8019CAC0(e->linksFB8[10 + i + j * 2]);
                e->linksFB8[10 + i + j * 2] = NULL;
                return;
            }
        }
    }
}

/* Spawns four type 0x141 objects on flag 0x20000000 of the game's word AA4, changes speedAC by flags 0x40000000 of
   that word and of flagsA14, spawns a type 0x129 object every third call that finds speedAC at zero, moves
   position7B8 by a step proportional to speedAC, and writes a partly random position60. */
void fn_8006EDB0(LinkedObject *e)
{
    GameVec3 delta = { 0.0f, 0.0f, 0.0f };
    f32 dt = GAME->value52484;
    GameVec3 moved = { 0.0f, 0.0f, 0.0f };
    GameVec3 offsets[2] = { { 0.0f, 168.0f, -608.0f }, { 0.0f, 103.0f, -585.0f } };
    GameVec3 shake = { 0.0f, 0.0f, 0.0f };
    LinkedObject *object;
    f32 value = 0.0f; /* the initialiser places 0.0f before the other scalars in the constant pool */
    s16 i, j; /* the loop indexes, then two random bits */

    if (GAME->flagsAA4 & 0x20000000) {
        e->sound804 = fn_80129E1C(e, 2, 0);
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 2; j++) {
                freeLink(e, i, j);
                if (i == 0) {
                    offsets[j].x = 200.0f;
                } else {
                    offsets[j].x = -200.0f;
                }
                object = fn_800C503C(0x141, 0x33, e->value84, 0);
                if (object != NULL) {
                    object->valueD4 = -1;
                    PSVECAdd(&object->position40, &offsets[j], &object->position40);
                    e->linksFB8[10 + i + j * 2] = object;
                }
            }
        }
    }
    if (GAME->flagsAA4 & 0x40000000) {
        if (!(e->flagsA14 & 0x40000000)) {
            e->speedAC += dt * 0.04f;
            if (e->speedAC > 1.2f) {
                e->speedAC = 1.2f;
            }
        }
        fn_8006F3B0(e);
    }
    if ((e->flagsA14 & 0x40000000) || !(GAME->flagsAA4 & 0x40000000)) {
        if (e->speedAC <= 0.0f) {
            e->speedAC = 0.0f;
            e->timer9DC = 0.0f;
            e->timerB0 += 1.0f;
            if (e->timerB0 >= 3.0f) {
                i = fn_8019D630() & 1;
                j = fn_8019D630() & 1;
                object = fn_800C503C(0x129, 1, e->value84, 0);
                if (object != NULL) {
                    if (i == 0) {
                        offsets[j].x = 200.0f;
                    } else {
                        offsets[j].x = -200.0f;
                    }
                    PSVECAdd(&object->position40, &offsets[j], &object->position40);
                    object->position60.x -= 4.0f;
                }
                e->timerB0 = 0.0f;
            }
        } else {
            if (fn_8018A114(&e->owner1060->vector19C, 14) == 0 && e->timer9DC != 0.0f) {
                e->timer9DC -= dt;
                if (e->timer9DC >= 2.0f) {
                    e->speedAC -= e->speedAC / e->timer9DC * dt;
                } else {
                    e->speedAC = 0.0f;
                }
            }
            fn_8006F880(e);
            fn_8006F3B0(e);
        }
    }
    if (!(e->flagsA14 & 0x20000000)) {
        delta.y = 0.0f;
        delta.x = 0.0f;
        if (e->flagsA14 & 0x40000000) {
            delta.z = e->speedAC * 30.0f * dt;
        } else {
            delta.z = e->speedAC * 20.0f * dt;
        }
        delta.z *= dt;
        moved = fn_8006F674(e->owner1060, delta, e->owner1060->transform.rotation);
        delta.z = moved.z;
        fn_800E9730(e->id304, &delta, 1, 0);
        PSVECAdd(&e->position7B8, &delta, &e->position7B8);
    }
    if (GAME->flagsAA4 & 0x10000000) {
        e->sound808 = fn_80129E1C(e, 3, 0);
    }
    if (!(e->flagsA14 & 0x40000000)) {
        e->timer9DC = 120.0f;
        if (e->speedAC >= 1.0f && fn_8018A114(&e->owner1060->vector19C, 6) != 0 && e->state92 == 6) {
            value = e->value7EC;
            if (ABS(value) < 3.0f) {
                e->flagsA14 |= 0x40000000;
                e->value7EC = 13.0f;
                fn_8006F670(e);
            }
        }
    }
    if ((u8)(fn_8019D630() % 3) == 0) {
        shake.x = fn_8019D704() * 10.0f * e->speedAC;
    }
    if ((u8)(fn_8019D630() % 3) == 0) {
        shake.z = fn_8019D704() * 10.0f * e->speedAC;
    }
    shake.y = 10.0f;
    e->position60 = shake;
}
