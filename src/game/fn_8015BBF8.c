#include "game.h"

/* The controller's own fields. */
typedef struct {
    u8 pad0[0x9C];
    s16 timer;
} StageCtl;

/* A word of Game that game.h does not name. */
typedef struct {
    u8 pad0[0x124];
    u32 flags124;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

GameEntity *fn_8015BD7C(s32);
void fn_800FE8D8(GameEntity *, s32, s32, s32, s32);
void fn_8019CF9C(void *);

/* fn_8015BD7C finds an entity by its state91. For each n of 8, 6, 4, 2 and 0, if one is at n and none is at the next
   number of the chain (9, 8, 6, 4, 2), fn_800FE8D8 gets that entity with n + 1. While one is at 9, the step from 6
   is held back until timer reaches 180. With flag 0x40 in Game+0x124 set it only calls fn_8019CF9C. */
void fn_8015BBF8(StageCtl *e)
{
    GameEntity *entity;
    s32 waiting;

    if (GAME_WORDS->flags124 & 0x40) {
        fn_8019CF9C(e);
        return;
    }
    entity = fn_8015BD7C(9);
    if (entity == NULL) {
        entity = fn_8015BD7C(8);
        if (entity != NULL) {
            fn_800FE8D8(entity, entity->kind90, 9, 0, 0);
            e->timer = 0;
        }
    }
    waiting = 0;
    if (fn_8015BD7C(9) != NULL) {
        waiting = ++e->timer < 180;
    }
    if (!waiting && fn_8015BD7C(8) == NULL) {
        entity = fn_8015BD7C(6);
        if (entity != NULL) {
            fn_800FE8D8(entity, entity->kind90, 7, 0, 0);
        }
    }
    entity = fn_8015BD7C(6);
    if (entity == NULL) {
        entity = fn_8015BD7C(4);
        if (entity != NULL) {
            fn_800FE8D8(entity, entity->kind90, 5, 0, 0);
        }
    }
    entity = fn_8015BD7C(4);
    if (entity == NULL) {
        entity = fn_8015BD7C(2);
        if (entity != NULL) {
            fn_800FE8D8(entity, entity->kind90, 3, 0, 0);
        }
    }
    entity = fn_8015BD7C(2);
    if (entity == NULL) {
        entity = fn_8015BD7C(0);
        if (entity != NULL) {
            fn_800FE8D8(entity, entity->kind90, 1, 0, 0);
        }
    }
}
