#include "game.h"
extern u8 lbl_80227600[];
extern const f32 lbl_80203CE8[];
extern const f32 lbl_80203CEC[];
extern const f32 lbl_80203CF0[];
extern const f32 lbl_80203CF4[];
extern const f32 lbl_80203CF8[];
s32 fn_800C3358(void *o, int a);
s32 fn_8019CAC0(void *o);
u8 *fn_800C503C(int a, int b, u32 c, int d);
void fn_8010FF68(u8 *e, int index) {
    f32 dt = lbl_803381B0->value52484;
    u8 *o;
    if (!(lbl_803381B0->flagsAA4 & 0x40000000)) {
        o = *(u8 **)(e + 0x1070);
        if (o != 0 && fn_800C3358(o, 0x163) != 0) {
            fn_8019CAC0(o);
        }
        {
            register int zero asm("r0") = 0;
            register Game *game asm("r11");
            __asm__ volatile("" : : "r"(zero));
            game = lbl_803381B0;
            *(u8 **)(e + 0x1070) = (u8 *)zero;
            {
                register u32 flags asm("r9") = game->flagsAA4;
                if (!(flags & 0x40000000)) {
                    if (e[0x10E4] == 0 || (index & 3) != 3) {
                        return;
                    }
                }
            }
        }
    }
    *(f32 *)(e + 0x10F0) += dt;
    if (*(f32 *)(e + 0x10F0) >= lbl_80203CE8[0]) {
        *(f32 *)(e + 0x10F0) = lbl_80203CEC[0];
    }
    o = fn_800C503C(0x13F, 0x2D, *(u32 *)(e + 0x84), lbl_80227600[index]);
    if (o != 0) {
        u8 *p = o + 0x114;
        *(u32 *)(o + 0x10C) = 0x01040100;
        *(f32 *)(o + 0xB4) = lbl_80203CF0[0];
        *(f32 *)(o + 0x98) = lbl_80203CF4[0];
        *(f32 *)(o + 0x238) = lbl_80203CF8[0];
        *(s32 *)p = 2;
        p[4] = e[0x90];
        p[5] = e[0x91];
        p[6] = e[0x92];
        p[7] = e[0x93];
    }
}
