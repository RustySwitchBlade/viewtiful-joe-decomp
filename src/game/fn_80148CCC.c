#include "game.h"

typedef struct {
    u8 pad0[0x90];
    u8 state90;
    u8 state91;
    u8 pad92[0xB0 - 0x92];
    f32 startY;
    u8 padB4[0xDC - 0xB4];
    GameEntity *actor;
    GameEntity *actorE0;
    GameEntity *actorE4;
    GameEntity *actorE8;
} StageCtl;

GameEntity *fn_800F47C8(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32);
void fn_800FE8D8(GameEntity *, s32, s32, s32, s32);

/* First state of a stage script: creates four actors, sets up those that were created and advances state90. */
void fn_80148CCC(StageCtl *e)
{
    GameEntity *actor;

    switch (e->state91) {
    case 0:
        actor = fn_800F47C8(-1, 0x40007, 0xB9, 0, 0xFF, 0.0f, 0.0f, -3900.0f, 16200.0f, 0x1000202, 0);
        e->actor = actor;
        if (actor != NULL) {
            actor->flags8C &= ~6;
            e->startY = actor->position184.y;
        }
        actor = fn_800F47C8(-1, 7, 0x26, 2, 0xFF, 0.0f, 2350.0f, -3900.0f, 12501.0f, 0x1000202, 0);
        e->actorE0 = actor;
        if (actor != NULL) {
            fn_800FE8D8(actor, 1, 0, 0, 0);
            actor->value78 = 1.5f;
            actor->value7C = 1.5f;
            actor->scale80 = 1.5f;
        }
        actor = fn_800F47C8(-1, 7, 0xFD, 2, 0xFF, 0.0f, 2350.0f, -3365.0f, 12501.0f, 0x1000202, 0);
        e->actorE8 = actor;
        if (actor != NULL) {
            fn_800FE8D8(actor, 1, 0, 0, 0);
            actor->value78 = 1.5f;
            actor->value7C = 1.5f;
            actor->scale80 = 1.5f;
        }
        actor = fn_800F47C8(-1, 7, 0x26, 2, 0xFF, 0.0f, 2524.0f, 0.0f, 4727.0f, 0x1000202, 0);
        e->actorE4 = actor;
        if (actor != NULL) {
            fn_800FE8D8(actor, 1, 0, 0, 0);
            actor->flags8C &= ~4;
        }
        e->state90++;
        e->state91 = 0;
        break;
    }
}
