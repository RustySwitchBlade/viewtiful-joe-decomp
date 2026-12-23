#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

extern f32 lbl_8033810C;
f32 fn_800E9358(const GameVec3 *a, const GameVec3 *b, f32 current, f32 maxStep);

void fn_80064914(u8 *owner, u8 *part)
{
    u8 *other = AT(u8 *, owner, 0x1068);
    u8 *player = (u8 *)&lbl_802C6280;
    AT(f32, part, 0x70) += fn_800E9358((GameVec3 *)(owner + 0x60), (GameVec3 *)(player + 0x60),
                                       AT(f32, part, 0x70) + AT(f32, other, 0x70) + AT(f32, owner, 0x70),
                                       lbl_8033810C * 0.1745329350233078f);
    while (AT(f32, part, 0x70) >= 3.1415927410125732f) AT(f32, part, 0x70) -= 6.2831854820251465f;
    while (AT(f32, part, 0x70) <= -3.1415927410125732f) AT(f32, part, 0x70) += 6.2831854820251465f;
}
