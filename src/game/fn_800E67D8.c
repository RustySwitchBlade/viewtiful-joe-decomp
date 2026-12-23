#include "game.h"
void fn_800E7168(void *e, int a, int b, int c, void *d, void *f, int g, void *h, f32 x, f32 y, void *i, s32 j, int k);
extern const f32 lbl_80202008[];
extern const f32 lbl_8020200C[];
extern u8 lbl_80223E48[];
extern u8 lbl_80223F28[];
extern u8 lbl_80223F2C[];
extern u8 lbl_802240EC[];
static inline void call(void *e, int a, int b, int c, void *d, void *f, int g, void *h, f32 x, f32 y, void *i, s32 j, int k) {
    fn_800E7168(e, a, b, c, d, f, g, h, x, y, i, j, k);
}
void fn_800E67D8(u8 *e) {
    register s32 j __asm__("r6") = *(s32 *)(e + 0x250);
    register u8 *i __asm__("r9") = lbl_802240EC;
    call(e, 5, 9, 0, lbl_80223E48, lbl_80223F28, 0, lbl_80223F2C, lbl_80202008[0], lbl_8020200C[0], i, j, 1);
    *(u32 *)(e + 0x8C) &= ~0x100;
}
