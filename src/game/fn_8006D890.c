#include "game.h"
#include "game_entity.h"

GameWorldObject *fn_800C513C(s32 id, s32 tag, GameVec3 *position);
u32 fn_8019D630(void);

#define RAND_ANGLE(x) ((f32)(x) * 360.0f * (1.0f / 4096.0f))
#define RAND() fn_8019D630()

/* Creates object id at pos, in e's group, with random value84, value88 and vector58, and position90.z set to value.
   vector58.y is 0..7 when pos->y is negative, else 15..24. */
void fn_8006D890(GameEntity *e, GameVec3 *pos, s32 id, f32 value)
{
    GameWorldObject *o = fn_800C513C(id, 2, pos);

    if (o != NULL) {
        o->group24C = e->group794;
        o->flags248 |= 0x40000;
        o->valueC4 = 0.97f;
        o->value70 = -1.3f;
        o->value88 = RAND_ANGLE((s32)(RAND() & 3) - 2);
        o->vector58.y = (f32)(pos->y < 0.0f ? (s32)(RAND() & 7) : (u8)(RAND() % 10) + 15);
        o->vector58.z = (f32)((u8)(RAND() % 10) - 5);
        o->vector58.x = (f32)((u8)(RAND() % 20) - 10);
        o->value88 = RAND_ANGLE((u8)(RAND() % 20) - 10);
        o->value84 = RAND_ANGLE((u8)(RAND() % 20) - 10);
        o->position90.z = value;
    }
}
