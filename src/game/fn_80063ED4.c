#include "game.h"

extern f32 lbl_8033810C;
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);

/* Adds to the part's yaw the step that takes the owner's yaw toward zero, and wraps it to -pi..pi. */
void fn_80063ED4(GameEntity *owner, GameEntity *part)
{
    part->transform.rotation.y += fn_800E93E8(owner->transform.rotation.y, 0.0f, lbl_8033810C * 0.06981317f);
    while (part->transform.rotation.y >= 3.1415927f) part->transform.rotation.y -= 6.2831855f;
    while (part->transform.rotation.y <= -3.1415927f) part->transform.rotation.y += 6.2831855f;
}
