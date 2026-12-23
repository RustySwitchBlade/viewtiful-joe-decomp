#include "game.h"
void fn_800E7168(void *e, int a, int b, int c, void *d, void *f, int g, void *h, f32 x, f32 y, void *i, s32 j, int k);
extern const f32 lbl_80202010[];
extern const f32 lbl_80202014[];
extern u8 lbl_80224170[];
extern u8 lbl_80224250[];
extern u8 lbl_80224254[];
extern u8 lbl_80224414[];
static inline void call(void *e, int a, int b, int c, void *d, void *f, int g, void *h, f32 x, f32 y, void *i, s32 j, int k) {
    fn_800E7168(e, a, b, c, d, f, g, h, x, y, i, j, k);
}
void fn_800E68B0(u8 *e) {
    register s32 j __asm__("r6") = *(s32 *)(e + 0x250);
    register u8 *i __asm__("r9") = lbl_80224414;
    call(e, 9, 9, 0, lbl_80224170, lbl_80224250, 0, lbl_80224254, lbl_80202010[0], lbl_80202014[0], i, j, 1);
    *(u32 *)(e + 0x8C) &= ~0x100;
}
