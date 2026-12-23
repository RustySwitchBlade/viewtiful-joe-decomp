#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_80121404(void *voice, void *slot, void *sound, u8 flag)
{
    AT(u16, voice, 0) = 1;
    AT(u32, voice, 4) = AT(u32, sound, 0xC);
    AT(u8, voice, 8) = AT(u8, sound, 5);
    AT(u8, voice, 9) = 2;
    AT(u8, voice, 0xA) = 1;
    AT(u32, voice, 0xC) = 0;
    AT(void *, voice, 0x14) = slot;
    AT(u16, voice, 0x18) = AT(u16, sound, 8);
    AT(u16, voice, 0x1A) = AT(u16, sound, 0xA);
    AT(u8, voice, 0x1C) = flag;
    AT(u16, slot, 0) = 1;
    AT(u32, slot, 4) = AT(u32, sound, 0xC);
    AT(u8, slot, 8) = AT(u8, sound, 5);
    AT(u16, slot, 0xA) = 0;
    AT(u16, slot, 0xC) = AT(u16, sound, 0x26);
    AT(void *, slot, 0x14) = voice;
}
