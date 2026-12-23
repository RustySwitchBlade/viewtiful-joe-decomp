#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

s32 fn_80122C0C(void *);
void fn_80122C4C(void *);
void fn_80122D54(void *);
s32 fn_80122E44(void *);
void fn_80122EE0(void *, void *);
void fn_80123078(void *);

void fn_80122B7C(void *state, void *player)
{
    u32 i;
    if (fn_80122C0C(player) != 0) return;
    fn_80122C4C(player);
    fn_80122D54(player);
    if (fn_80122E44(player) != 0) return;
    for (i = 0; i < AT(u32, state, 0x50); i++) fn_80122EE0(state, player);
    fn_80123078(player);
}
