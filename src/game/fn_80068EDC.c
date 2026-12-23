#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

double fn_801B527C(double);

void fn_80068EDC(u8 *obj)
{
    u16 count = AT(u16, obj, 0xB78);
    s16 n = count;
    s32 c;

    if (n == 0) {
        return;
    }
    if ((AT(f32, obj, 0xB74) += 40.0f) >= 360.0f) {
        AT(f32, obj, 0xB74) -= 360.0f;
        if (n != -1) {
            if ((s16)(AT(u16, obj, 0xB78) = count - 1) <= 0) {
                AT(u8, obj, 0x274) = 0xFF;
                AT(u8, obj, 0x275) = 0xFF;
                AT(u8, obj, 0x276) = 0xFF;
                AT(u8, obj, 0x277) = 0xFF;
                AT(s16, obj, 0xB78) = 0;
                AT(u32, obj, 0x8C) &= ~0x10;
                return;
            }
        }
    }
    c = (f32)fn_801B527C(AT(f32, obj, 0xB74) * 3.1415927f / 180.0f) * 112.0f + 128.0f;
    AT(u32, obj, 0x8C) |= 0x10;
    AT(u8, obj, 0x275) = c;
    AT(u8, obj, 0x276) = c;
}
