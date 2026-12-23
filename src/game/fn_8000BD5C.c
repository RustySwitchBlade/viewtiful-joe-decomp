#include "game.h"

void *memset(void *, int, u32);
extern s8 lbl_80263660[];
void fn_8000BA48(void);
void fn_800E3330(s32);
void fn_8019CAC0(void);

void fn_8000BD5C(void) {
    u32 flags = lbl_803381B4;

    if ((flags & 0x00400000) == 0) {
        while (lbl_80263660[0] != 0 && lbl_80263660[0] != 6) {
            fn_8000BA48();
            fn_800E3330(1);
        }
    }
    {
        u8 *state = lbl_80263660;
        register u32 value __asm__("r3") = *(u32 *)(state + 4);
        {
            register u32 *flagPtr __asm__("r11") = &lbl_803381B4;
            flags = *flagPtr;
            *flagPtr = flags & 0xFFBFFFFF;
        }
        if (value != 0) fn_8019CAC0();
        value = *(u32 *)(state + 8);
        if (value != 0) fn_8019CAC0();
        memset(state, 0, 12);
    }
    ((u8 *)lbl_803381B0)[0xD8] = ((u8 *)lbl_803381B0)[0xC8C];
    ((u8 *)lbl_803381B0)[0xD9] = ((u8 *)lbl_803381B0)[0xC8D];
}
