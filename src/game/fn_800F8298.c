#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void *fn_80129D10(int a, int b);

void fn_800F8298(u8 *obj)
{
    int state = AT(u8, obj, 0x91);
    switch ((u8)state) {
    case 0:
        if (AT(u32, obj, 0x790) & 0x40000) {
            fn_80129D10(1, 7);
            AT(u8, obj, 0x91)++;
        }
        break;
    case 1:
        if ((AT(f32, obj, 0x64) -= 2.0f) < AT(f32, obj, 0x7B0) - 40.0f) {
            AT(u8, obj, 0x91) = state + 1;
        }
        break;
    case 2:
        if ((AT(f32, obj, 0x68) += 5.0f) > AT(f32, obj, 0x7B4) + 125.0f) {
            AT(u8, obj, 0x91) = state + 1;
        }
        break;
    }
}
