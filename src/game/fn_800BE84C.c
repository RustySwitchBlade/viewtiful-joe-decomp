#include "game.h"
#include "game_entity.h"

/* The fields of fn_800C513C's object that are set here. */
typedef struct SpawnedObject {
    u8 pad0[0x5C];
    f32 value5C;
    u8 pad60[0x98 - 0x60];
    f32 value98;
    f32 value9C;
    u8 padA0[0xD0 - 0xA0];
    u32 flagsD0;
} SpawnedObject;

SpawnedObject *fn_800C513C(s32, s32, GameVec3 *);
f32 fn_8019D6A4(void);

/* Counts the part's timerB0 down and, each time it falls below 0, creates an object of type 0x129 at the part's
 * vector19C, 100 lower in x, and restarts the timer at 12. */
void fn_800BE84C(GameEntity *owner, GameEntity *part)
{
    f32 dt = lbl_803381B0->value52484;
    GameVec3 position = part->vector19C;
    SpawnedObject *object;

    position.x -= 100.0f;
    part->timerB0 -= dt;
    if (part->timerB0 < 0.0f) {
        object = fn_800C513C(0x129, 1, &position);
        if (object != NULL) {
            object->flagsD0 |= 0x102000;
            object->value98 = fn_8019D6A4() * 2.0f + 1.0;
            object->value5C = fn_8019D6A4() * 5.0f + 4.0f;
            object->value9C = 0.05f;
        }
        part->timerB0 = 12.0f;
    }
}
