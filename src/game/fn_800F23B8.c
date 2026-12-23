#include "game.h"

/* Sets timerB0 to 60 and advances the state at 0x90. */
void fn_800F23B8(GameEntity *entity)
{
    entity->timerB0 = 60.0f;
    entity->kind90++;
}
