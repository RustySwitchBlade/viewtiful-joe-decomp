#include "game.h"
void fn_800E7168(void *e, int a, int b, int c, void *d, void *f, int g, void *h, f32 x, f32 y, void *i, s32 j, int k);
extern const f32 lbl_80202020[];
extern const f32 lbl_80202024[];
extern u8 lbl_802247C0[];
extern u8 lbl_802248A0[];
extern u8 lbl_802248A4[];
extern u8 lbl_80224A64[];
static inline void call(void *e, int a, int b, int c, void *d, void *f, int g, void *h, f32 x, f32 y, void *i, s32 j, int k) {
    fn_800E7168(e, a, b, c, d, f, g, h, x, y, i, j, k);
}
void fn_800E6A60(u8 *e) {
    register s32 j __asm__("r6") = *(s32 *)(e + 0x250);
    register u8 *i __asm__("r9") = lbl_80224A64;
    call(e, 2, 7, 0, lbl_802247C0, lbl_802248A0, 0, lbl_802248A4, lbl_80202020[0], lbl_80202024[0], i, j, 4);
    *(u32 *)(e + 0x8C) &= ~0x100;
}
