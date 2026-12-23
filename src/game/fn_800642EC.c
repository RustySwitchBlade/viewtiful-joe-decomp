#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

extern f32 lbl_8033810C;
f32 fn_800E9408(f32, f32, f32);

void fn_800642EC(u8 *owner, u8 *part)
{
    u8 *target = AT(u8 *, owner, 0x1070);
    AT(f32, part, 0x6C) += fn_800E9408(AT(f32, part, 0x6C), 0.0f, lbl_8033810C * 0.008726646192371845f);
    while (AT(f32, part, 0x6C) >= 3.1415927410125732f) AT(f32, part, 0x6C) -= 6.2831854820251465f;
    while (AT(f32, part, 0x6C) <= -3.1415927410125732f) AT(f32, part, 0x6C) += 6.2831854820251465f;
    AT(f32, target, 0x68) += lbl_8033810C * 4.0f;
    if (AT(f32, target, 0x68) >= 0.0f) AT(f32, target, 0x68) = 0.0f;
}
