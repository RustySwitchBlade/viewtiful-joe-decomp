#include "game.h"
extern const f32 lbl_801F9AB0[];
extern const f32 lbl_801F9AB4[];
extern const f32 lbl_801F9AB8[];
extern const f32 lbl_801F9ABC[];
int fn_800FE8C0(GameEntity *e, int a, int b);
u8 *fn_800C503C(int a, int b, u32 c, int d);
int fn_80045684(GameEntity *e) {
    u8 *o;
    if (e->state95 > 1 && (lbl_803381B0->flagsAA4 & 0x40000000) && e->transform.position.y <= e->referenceY) {
        {
            register GameEntity* arg __asm__("r3");
            __asm__ volatile("" ::: "r3");
            arg = e;
            __asm__ volatile("");
            fn_800FE8C0(arg, 1, 1);
        }
        *((u8 *)e + 0x9A) = 0;
        e->value7C4 = lbl_801F9AB0[0];
        e->timerB0 = lbl_801F9AB4[0];
        o = fn_800C503C(0x128, 1, e->value84, 0x10);
        if (o != 0) {
            *(u32 *)(o + 0x10C) = 0x01040100;
            *(f32 *)(o + 0x98) = lbl_801F9AB8[0];
            *(f32 *)(o + 0x5C) = lbl_801F9AB8[0];
            *(f32 *)(o + 0x9C) = lbl_801F9ABC[0];
            *(s16 *)(o + 0xD4) = 0x32;
        }
        o = fn_800C503C(0x128, 1, e->value84, 0x13);
        if (o != 0) {
            *(u32 *)(o + 0x10C) = 0x01040100;
            *(f32 *)(o + 0x98) = lbl_801F9AB8[0];
            *(f32 *)(o + 0x5C) = lbl_801F9AB8[0];
            *(f32 *)(o + 0x9C) = lbl_801F9ABC[0];
            *(s16 *)(o + 0xD4) = 0x32;
        }
        return 1;
    }
    return 0;
}
