#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

extern u8 lbl_802D95C0[];
u32 ARGetBaseAddress(void);
void OSReport(const char *, ...);
void fn_80122574(void);
void fn_80126740(void);
void fn_8011FD08(void);
void fn_80121CA4(void);
void fn_801261E4(void);
void fn_8012371C(void);
void fn_80125A00(void);
void fn_80126138(void);

void fn_801224C8(void)
{
    u8 *p = lbl_802D95C0;
    s32 i;
    u8 *sound;
    u32 base;
    for (i = 0; i < 0xA4; i++) *p++ = 0;
    sound = lbl_802D95C0;
    base = ARGetBaseAddress();
    AT(u32, sound, 0xC) = base;
    AT(u32, sound, 0x10) = base + 0x100;
    OSReport("A-RAM ADDRESS : %08XH\n", AT(u32, sound, 0x10));
    fn_80122574();
    AT(s32, sound, 0x18) = 0;
    AT(s32, sound, 0x1C) = 1;
    AT(u16, sound, 0x26) = 0xD37;
    fn_80126740();
    fn_8011FD08();
    fn_80121CA4();
    fn_801261E4();
    fn_8012371C();
    fn_80125A00();
    fn_80126138();
}
