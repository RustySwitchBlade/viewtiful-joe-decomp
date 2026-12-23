#include "game.h"

extern f32 lbl_8033810C;
int fn_80129E1C(GameEntity *owner, int sound, int b);
f32 fn_800E9124(const GameVec3 *a, const GameVec3 *b);

/* Pitches the part toward the player, sets 0x20000000 in the owner's flags once it is within a degree, and
   raises the z of the entity at 0x1070 to 0. */
void fn_800643E4(GameEntity *owner, GameEntity *part)
{
    GameEntity *player = &lbl_802C6280;
    GameEntity *slide = owner->link1070;
    GameEntity *base = owner->owner1068;
    GameVec3 from;
    GameVec3 to;
    f32 angle;

    if (part->state92 == 0) {
        fn_80129E1C(owner, 7, 0);
        part->state92++;
    }
    from.x = part->transform.position.x + base->transform.position.x + owner->transform.position.x;
    from.y = part->transform.position.y + base->transform.position.y + owner->transform.position.y;
    from.z = part->transform.position.z + base->transform.position.z + owner->transform.position.z;
    to = player->transform.position;
    to.y += ((GameTransform *)player->value84)->position.y;
    angle = fn_800E9124(&from, &to);
    if (angle >= 1.5707964f) angle = 3.1415927f - angle;
    if (angle <= -1.5707964f) angle = -3.1415927f - angle;
    if (angle < 0.0f) angle = 0.0f;
    if (angle > 0.5235988f) angle = 0.5235988f;
    part->transform.rotation.x += fn_800E9408(part->transform.rotation.x, -angle, lbl_8033810C * 0.008726646f);
    owner->flagsA14 &= ~0x20000000;
    angle += part->transform.rotation.x;
    while (angle >= 3.1415927f) angle -= 6.2831855f;
    while (angle <= -3.1415927f) angle += 6.2831855f;
    if (angle > -0.017453292f && angle < 0.017453292f) owner->flagsA14 |= 0x20000000;
    slide->transform.position.z += lbl_8033810C * 4.0f;
    if (slide->transform.position.z >= 0.0f) slide->transform.position.z = 0.0f;
}
