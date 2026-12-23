#include "game.h"

/* The entity fields this function uses; the list links are at 0x784 and 0x788. */
typedef struct Actor {
    u8 pad0[0x94];
    u8 state94;
    u8 pad95[0x98 - 0x95];
    u16 id98;
    u8 value9A;
    u8 pad9B[0x784 - 0x9B];
    struct Actor *next784;
    struct Actor *prev788;
} Actor;

/* The words of Game this function uses. */
typedef struct {
    u8 pad0[4];
    Actor *actor4;
    u8 pad8[0xC78 - 0x8];
    Actor *usedC78;
    Actor *freeC7C;
} GameWords;
#define GAME ((GameWords *)lbl_803381B0)

void fn_8019D2C8(Actor *);

/* Moves an entity from Game's free list to the front of its used list, resets it and sets its type: the first free one
   for id -1, else the one with that id. Id 0 is the entity at Game's 0x4, which is on no list. NULL if there is none. */
Actor *fn_8019C478(u8 type, s32 id) {
    Actor *used = GAME->usedC78;
    Actor *actor = GAME->freeC7C;

    if (id == 0) {
        actor = GAME->actor4;
        fn_8019D2C8(actor);
        actor->state94 = type;
        actor->value9A = type;
        return actor;
    }
    if (actor == NULL) {
        return NULL;
    }
    if (id == -1) {
        GAME->freeC7C = actor->next784;
    } else {
        while (actor != NULL && actor->id98 != id) {
            actor = actor->next784;
        }
        if (actor == NULL) {
            return NULL;
        }
        if (actor == GAME->freeC7C) {
            GAME->freeC7C = actor->next784;
        }
    }
    if (actor->prev788 != NULL) {
        actor->prev788->next784 = actor->next784;
    }
    if (actor->next784 != NULL) {
        actor->next784->prev788 = actor->prev788;
    }
    actor->next784 = used;
    actor->prev788 = NULL;
    if (used != NULL) {
        used->prev788 = actor;
    }
    GAME->usedC78 = actor;
    fn_8019D2C8(actor);
    actor->state94 = type;
    actor->value9A = type;
    return actor;
}
