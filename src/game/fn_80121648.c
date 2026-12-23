#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

extern u16 lbl_802D95E2[];

s16 fn_80125FB0(s32);
void fn_80121FBC(u8 *);
void fn_80121F50(u8 *);
void fn_80122018(u8 *);

void fn_80121648(u8 *voice, u8 *note, u8 *program)
{
    s32 value;

    value = note[0x1D];
    if (!(value & 0x80) || !((value = program[0x6]) & 0x80)) {
        AT(u16, voice, 0x4C) = (s8)value;
    } else {
        AT(u16, voice, 0x4C) = fn_80125FB0(AT(s32, AT(u8 *, voice, 0x2C), 0x4) / 0x10000);
    }
    value = note[0x1E];
    if (!(value & 0x80)) {
        AT(u16, voice, 0x4E) = (s8)value;
    } else if (!((value = program[0x12]) & 0x80)) {
        AT(u16, voice, 0x4E) = (s8)value;
    } else {
        AT(u16, voice, 0x4E) = AT(u16, voice, 0x4C);
    }
    AT(u16, voice, 0x50) = AT(u16, voice, 0x4C) = AT(u16, voice, 0x4C) << 8;
    AT(u16, voice, 0x52) = AT(u16, voice, 0x4E) = AT(u16, voice, 0x4E) << 8;
    if ((lbl_802D95E2[0] & 2) && !(AT(u16, voice, 0xC) & 2)) {
        AT(u16, voice, 0x0) |= 0x10;
        fn_80121FBC(voice);
    }
    fn_80121F50(voice);
    fn_80122018(voice);
}
