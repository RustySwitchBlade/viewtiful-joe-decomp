#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

u32 fn_8019D630(void);
f32 fn_8019D704(void);

void fn_800EE918(void *thing)
{
    if ((u8)(fn_8019D630() % 3) != 0) return;
    AT(f32, thing, 0x60) = fn_8019D704() * AT(f32, thing, 0xA8) + AT(f32, thing, 0x60);
    AT(f32, thing, 0x64) = fn_8019D704() * AT(f32, thing, 0xA8) + AT(f32, thing, 0x64);
    AT(f32, thing, 0x68) = fn_8019D704() * AT(f32, thing, 0xA8) + AT(f32, thing, 0x68);
}
