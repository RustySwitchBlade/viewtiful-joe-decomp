#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_800E9730(void *, GameVec3 *, s32, s32);

void fn_800F761C(void *thing)
{
    GameVec3 offset;
    offset.x = 0.0f;
    offset.y = AT(f32, thing, 0x64) - AT(f32, thing, 0x260);
    offset.z = 0.0f;
    fn_800E9730(AT(void *, thing, 0x304), &offset, 1, 0);
}
