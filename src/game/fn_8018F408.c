#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

u8 *fn_800C513C(s32, s32, void *);
void fn_800C52FC(void *, s32, s32, s32, s32, f32, f32, f32, f32);

void fn_8018F408(s32 kind, void *position, f32 size, s32 color, u32 flags)
{
    u8 *effect;
    if (kind == 0) return;
    effect = fn_800C513C(kind, 0, position);
    if (effect == 0) return;
    fn_800C52FC(effect, 0, color, 0xFF, 0, 0.9800000190734863f, 1.0f, size, 0.0f);
    AT(u32, effect, 0xD0) |= 0x80;
    if (flags & 1) AT(u32, effect, 0xD0) |= 0x400000;
    AT(f32, effect, 0x74) = 1.5707963705062866f;
}
