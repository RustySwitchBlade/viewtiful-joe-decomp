#include "game.h"
#include "game_entity.h"

GameWorldObject *fn_800C503C(int type, int a, u32 b, int c);
u32 fn_8019D630(void);

/* Spawns object 0x3A3 for `kind` (2 to 5). Its rotation depends on the kind, its position on the
   kind and on a mode chosen by the game flags and valueA4; if a random bit is set it gets flag 2 and
   a further offset. */
void fn_8007A5B0(GameEntity *entity, s32 kind)
{
    GameWorldObject *object;
    s32 mode;

    if ((lbl_803381B0->flagsAA4 & 0x40000000) && lbl_803381B0->value52453 != 0) {
        mode = 2;
    } else if (entity->valueA4 <= 300.0f) {
        mode = 0;
    } else if (entity->valueA4 <= 480.0f) {
        mode = 1;
    } else {
        mode = 0;
    }
    object = fn_800C503C(0x3A3, 1, entity->value84, kind);
    if (object != NULL) {
        object->flagsD0 |= 0x80;
        if (fn_8019D630() & 1) {
            object->flagsD0 |= 2;
        }
        object->flags10C = 0x1040100;
        /* the original still compares the mode here, although the three cases do the same */
        if (mode == 2) {
            object->position90.z = entity->value7CC;
        } else if (mode == 1) {
            object->position90.z = entity->value7CC;
        } else {
            object->position90.z = entity->value7CC;
        }
        if (kind == 2) {
            object->vector74.x = -GAME_PI / 2.0f;
            object->vector74.z = GAME_PI / 2.0f;
            if (mode == 2) {
                object->position.y = 50.0f;
            } else if (mode == 1) {
                object->position.y = 0.0f;
            } else {
                object->position.y = entity->value7C8 + -20.0f;
            }
            object->position.z = -3.0f;
            if (object->flagsD0 & 2) {
                object->position.z += 28.0f;
            }
        } else if (kind == 3) {
            object->vector74.x = -GAME_PI / 2.0f;
            object->vector74.z = -GAME_PI / 2.0f;
            if (mode == 2) {
                object->position.y = -50.0f;
            } else if (mode == 1) {
                object->position.y = 0.0f;
            } else {
                object->position.y = 20.0f - entity->value7C8;
            }
            object->position.z = -20.0f;
            if (object->flagsD0 & 2) {
                object->position.z += 30.000002f;
            }
        } else if (kind == 4) {
            object->vector74.x = GAME_PI / 2.0f;
            object->vector74.y = -GAME_PI / 2.0f;
            object->vector74.z = GAME_PI / 2.0f;
            if (mode == 2) {
                object->position.z = 50.0f;
            } else if (mode == 1) {
                object->position.z = 0.0f;
            } else {
                object->position.z = entity->value7C8 + -20.0f;
            }
            object->position.y = -20.0f;
            if (object->flagsD0 & 2) {
                object->position.y += 30.000002f;
            }
        } else if (kind == 5) {
            object->vector74.x = GAME_PI / 2.0f;
            object->vector74.y = GAME_PI / 2.0f;
            object->vector74.z = GAME_PI / 2.0f;
            if (mode == 2) {
                object->position.z = -50.0f;
            } else if (mode == 1) {
                object->position.z = 0.0f;
            } else {
                object->position.z = 20.0f - entity->value7C8;
            }
            object->position.y = 20.0f;
            if (object->flagsD0 & 2) {
                object->position.y -= 30.000002f;
            }
        }
    }
}
