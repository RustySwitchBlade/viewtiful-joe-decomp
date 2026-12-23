#include "game.h"

extern f32 lbl_801FEB84[];
extern f32 lbl_801FEB88[];
void *fn_8009F3C4(f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32);
void fn_8008BDBC(void *, void *);
void fn_8009E564(void *, void *);

void *fn_800A016C(void *arg) {
    u8 *e = (u8 *)arg;
    u32 flags = *(u32 *)(e + 0x790);
    void *result = 0;
    s32 anim = 0;
    s32 kind = 0;

    if (flags & 0x2000) {
        result = fn_8009F3C4(lbl_801FEB88[0], *(f32 *)(e + 0x184), *(f32 *)(e + 0x188) + lbl_801FEB84[0], *(f32 *)(e + 0x18c), 0, 0x6b707, 0x75, 0, 0xff, 0x1202, e[0x831], e[0x794]);
        if (result != 0) kind = 1;
    } else if (flags & 0x8000) {
        result = fn_8009F3C4(lbl_801FEB88[0], *(f32 *)(e + 0x184), *(f32 *)(e + 0x188) + lbl_801FEB84[0], *(f32 *)(e + 0x18c), 0, 0x6b707, 0x90, 0, 0xff, 0x1202, e[0x831], e[0x794]);
        if (result != 0) kind = 1;
    } else if (flags & 0x02000000) {
        u32 model = *(u32 *)((u8 *)lbl_803381B0 + 0xc8c) & 0xffff0000;
        if (model == 0x01010000) { kind = 1; anim = 0x9e; }
        if (model == 0x02010000) { kind = 2; anim = 0xb1; }
        if (model == 0x03010000) { kind = 2; anim = 0x51; }
        if (anim != 0) {
            result = fn_8009F3C4(lbl_801FEB88[0], *(f32 *)(e + 0x184), *(f32 *)(e + 0x188) + lbl_801FEB84[0], *(f32 *)(e + 0x18c), 0, 0x6b707, anim, 0, 0xff, 0x1202, e[0x831], e[0x794]);
        }
    }
    if (result != 0) {
        switch (kind) {
        case 1: fn_8008BDBC(result, arg); break;
        case 2: fn_8009E564(result, arg); break;
        }
    }
    return result;
}
