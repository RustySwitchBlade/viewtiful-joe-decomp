#include "game.h"

GameWorldObject *fn_800C503C(int type, int a, u32 b, int c);
void fn_800FE8C0(GameEntity *entity, int a, int b);

#define GAME_BYTE160 (*((s8 *)lbl_803381B0 + 0x160))

/* Picks a bit of flags17C from the game's byte 0x160, creates four objects of type 0x295 linked to value84, two each
   at x -30 and x 30, all at z -120, and sets kind90 to 1. */
void fn_800EBAFC(GameEntity *e) {
    GameWorldObject *object;

    e->flags8C |= 0x700;
    e->flags17C &= ~0x78000000;
    if (GAME_BYTE160 == 0) {
        e->flags17C |= 0x40000000;
    } else if (GAME_BYTE160 == 6) {
        e->flags17C |= 0x20000000;
    } else if (GAME_BYTE160 == 7) {
        e->flags17C |= 0x08000000;
    } else if (GAME_BYTE160 == 8) {
        e->flags17C |= 0x10000000;
    }
    object = fn_800C503C(0x295, 0, e->value84, 0);
    if (object != NULL) {
        object->flagsD0 |= 0x2080;
        object->position.x = -30.0f;
        object->position.z = -120.0f;
        object->vector74.y = -1.5707964f;
        object->position90.z = 2.5f;
        object->valueD4 = -1;
    }
    object = fn_800C503C(0x295, 0, e->value84, 0);
    if (object != NULL) {
        object->flagsD0 |= 0x2080;
        object->position.x = -30.0f;
        object->position.z = -120.0f;
        object->vector74.y = -1.5707964f;
        object->vector74.z = 1.5707964f;
        object->position90.z = 2.5f;
        object->valueD4 = -1;
    }
    object = fn_800C503C(0x295, 0, e->value84, 0);
    if (object != NULL) {
        object->flagsD0 |= 0x2080;
        object->position.x = 30.0f;
        object->position.z = -120.0f;
        object->vector74.y = -1.5707964f;
        object->position90.z = 2.5f;
        object->valueD4 = -1;
    }
    object = fn_800C503C(0x295, 0, e->value84, 0);
    if (object != NULL) {
        object->flagsD0 |= 0x2080;
        object->position.x = 30.0f;
        object->position.z = -120.0f;
        object->vector74.y = -1.5707964f;
        object->vector74.z = 1.5707964f;
        object->position90.z = 2.5f;
        object->valueD4 = -1;
    }
    fn_800FE8C0(e, 1, 0);
}
