#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_80070184(void *thing)
{
    void *other = AT(void *, AT(void *, thing, 0x1060), 0x1060);
    AT(GameVec3, thing, 0x60) = AT(GameVec3, other, 0x60);
    AT(f32, thing, 0x64) += 100.0f;
}
