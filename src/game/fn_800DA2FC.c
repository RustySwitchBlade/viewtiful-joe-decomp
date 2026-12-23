#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_800DA2FC(s32 index)
{
    f32 table[10] = {59940.0f, 59940.0f, 59940.0f, 59940.0f, 59940.0f, 59940.0f, 59940.0f, 59940.0f, 59940.0f, 59940.0f};
    AT(f32, lbl_803381B0, 0xB8) = table[index];
}
