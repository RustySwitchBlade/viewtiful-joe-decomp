#include "game.h"

/* The game state fields used here; fn_8009FEC0 fills the three lists. */
typedef struct FCA0Game {
    u8 pad0[0xA70];
    u32 flagsA70;
    u32 flagsA74;
    u8 padA78[0x52508 - 0xA78];
    u16 state97s[16];
    u16 state94s[16];
    u32 masks[16];
    s16 count;
} FCA0Game;

/* The entity fields used here. */
typedef struct FCA0Entity {
    u8 pad0[0x94];
    u8 state94;
    u8 pad95[0x97 - 0x95];
    u8 state97;
    u8 pad98[0x250 - 0x98];
    struct FCA0Entity *link250;
    u8 pad254[0x7A8 - 0x254];
    u32 flags7A8;
} FCA0Entity;

typedef struct FCA0Entry {
    u8 state94;
    u8 state97;
    u32 mask;
} FCA0Entry;

#define WORK ((FCA0Game *)lbl_803381B0)

/* Tells whether an entity passes a check that is only made while bit 0x80 of flagsA70 is set. The entity fails if
   flagsA74 blocks the mask, if it or its link250 is in the game state's lists with a common mask bit, or if the
   entity itself is in the local table with one. Otherwise state97 decides, for mask bits 2 and 4 separately. */
s32 fn_8009FCA0(FCA0Entity *entity, u32 mask)
{
    FCA0Entry table[2] = {{0x49, 4, 6}, {0x4A, 4, 6}};
    FCA0Entity *link = entity->link250;
    s16 tableCount = 2;
    s16 i;

    if (!(WORK->flagsA70 & 0x80)) {
        return 0;
    }
    if ((mask & 4) && (WORK->flagsA74 & 0x80000000)) {
        return 0;
    }
    if ((mask & 2) && (WORK->flagsA74 & 0x40000000)) {
        return 0;
    }
    for (i = 0; i < WORK->count; i++) {
        if (entity->state94 == WORK->state94s[i] && entity->state97 == WORK->state97s[i] && (mask & WORK->masks[i])) {
            return 0;
        }
        if (link != NULL && link->state94 == WORK->state94s[i] && link->state97 == WORK->state97s[i] &&
            (mask & WORK->masks[i])) {
            return 0;
        }
    }
    for (i = 0; i < tableCount; i++) {
        if (entity->state94 == table[i].state94 && entity->state97 == table[i].state97 && (mask & table[i].mask)) {
            return 0;
        }
    }
    if (mask & 2) {
        if (entity->state97 == 3 && !(entity->flags7A8 & 0x80000000)) {
            return 1;
        }
        if (entity->state97 == 4) {
            return 1;
        }
        if (entity->state97 == 2 && link->state97 != 1) {
            return 1;
        }
    }
    if (mask & 4) {
        if (entity->state97 == 3) {
            return 1;
        }
        if (entity->state97 == 4) {
            return 1;
        }
        if (entity->state97 == 2 && link->state97 != 1) {
            return 1;
        }
    }
    return 0;
}

/* No linked code or data refers to this word; it follows the table of fn_8009FCA0 in the original. */
const f32 lbl_801FEB80 __attribute__((section(".rodata"))) = 0.0f;
