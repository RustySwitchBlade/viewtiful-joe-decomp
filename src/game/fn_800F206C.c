#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void *fn_8019D610(s32, s32);
void PSMTXMultVec(void *, GameVec3 *, GameVec3 *);
void *fn_800C513C(s32, s32, GameVec3 *);

void fn_800F206C(void *thing)
{
    GameVec3 point;
    void *part = fn_8019D610(AT(s32, thing, 0x84), 0);
    void *effect;
    point.x = AT(f32, part, 0x60);
    point.y = AT(f32, part, 0x64) - 260.0f;
    point.z = AT(f32, part, 0x68) - 50.0f;
    PSMTXMultVec(part, &point, &point);
    effect = fn_800C513C(0x204, 1, &point);
    if (effect == 0) return;
    AT(u32, effect, 0xD0) |= 0x2000;
    AT(f32, effect, 0x9C) = 0.10000000149011612f;
}
