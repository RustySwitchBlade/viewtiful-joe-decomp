#include "game.h"

extern f32 lbl_8021E4BC[];

/* Moves the entity in y by the next of the 8 steps in lbl_8021E4BC; each step is used for 4 calls. */
void fn_800AED08(GameEntity *entity)
{
    entity->state93++;
    entity->transform.position.y += lbl_8021E4BC[(entity->state93 >> 2) & 7];
}
