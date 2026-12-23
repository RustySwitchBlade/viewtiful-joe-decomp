#include "game.h"

void *fn_800C503C(s32, s32, s32, s32);
f32 fn_8019D6A4(void);
f32 fn_8019D704(void);
extern f32 lbl_80207CC8[];
extern f32 lbl_80207CCC[];
extern f32 lbl_80207CD0[];

void fn_801440A0(void *arg0) {
    u8 *o;
    f32 scale;
    f32 speed;
    f32 t;

    o = fn_800C503C(0x12F, 1, *(s32 *)(*(u8 **)((u8 *)arg0 + 0xE4) + 0x84), 0);
    if (o != NULL) {
        *(f32 *)(o + 0x44) = fn_8019D6A4() * lbl_80207CC8[0];
        t = fn_8019D704();
        scale = lbl_80207CCC[0];
        *(f32 *)(o + 0x58) = t * scale;
        *(f32 *)(o + 0x5C) = fn_8019D704() * scale;
        t = fn_8019D704();
        speed = lbl_80207CD0[0];
        *(f32 *)(o + 0x60) = t * scale;
        *(f32 *)(o + 0x88) = speed;
        *(f32 *)(o + 0x98) = fn_8019D6A4() * speed;
        *(s32 *)(o + 0x10C) = 0x01040100;
    }
}
