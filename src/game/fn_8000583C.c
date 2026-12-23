#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void *fn_8019CD00(void);
void fn_800EA618(void *, s32, s32);

void *fn_8000583C(u32 flags, f32 a, f32 b, f32 c, f32 d, f32 e)
{
    void *entry = fn_8019CD00();
    if (entry == 0) return 0;
    AT(f32, entry, 4) = a;
    AT(f32, entry, 0x10) = b;
    AT(f32, entry, 0x18) = c;
    AT(f32, entry, 8) = d;
    AT(f32, entry, 0xC) = e;
    AT(u32, entry, 0) = flags | 0x01000003;
    fn_800EA618((u8 *)entry + 0x20, 0, -2);
    return entry;
}
