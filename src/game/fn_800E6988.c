#include "game.h"
void fn_800E7168(void *e, int a, int b, int c, void *d, void *f, int g, void *h, f32 x, f32 y, void *i, s32 j, int k);
extern const f32 lbl_80202018[];
extern const f32 lbl_8020201C[];
extern u8 lbl_8022473C[];
extern u8 lbl_80224498[];
extern u8 lbl_80224578[];
extern u8 lbl_8022457C[];
static inline void call(void *e, int a, int b, int c, void *d, void *f, int g, void *h, f32 x, f32 y, void *i, s32 j, int k) {
    fn_800E7168(e, a, b, c, d, f, g, h, x, y, i, j, k);
}
void fn_800E6988(u8 *e) {
    register s32 j __asm__("r6") = *(s32 *)(e + 0x250);
    register u8 *i __asm__("r9") = lbl_8022473C;
    call(e, 7, 5, 4, lbl_80224498, lbl_80224578, 8, lbl_8022457C, lbl_80202018[0], lbl_8020201C[0], i, j, 2);
    *(u32 *)(e + 0x8C) &= ~0x100;
}
