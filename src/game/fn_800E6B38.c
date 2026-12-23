#include "game.h"
void fn_800E7168(void *e, int a, int b, int c, void *d, void *f, int g, void *h, f32 x, f32 y, void *i, s32 j, int k);
extern const f32 lbl_80202028[];
extern const f32 lbl_8020202C[];
extern u8 lbl_80224D8C[];
extern u8 lbl_80224AE8[];
extern u8 lbl_80224BC8[];
extern u8 lbl_80224BCC[];
void fn_800E6B38(u8 *e) {
    s32 v = *(s32 *)(e + 0x250);
    fn_800E7168(e, 3, 9, 4, lbl_80224AE8, lbl_80224BC8, 8, lbl_80224BCC, 34.0f, -8.0f, lbl_80224D8C, v, 4);
}
