#include "game.h"
extern const f32 lbl_801F9F68[];
extern const f32 lbl_801F9F6C[];
extern const f32 lbl_801F9F70[];
int fn_80129D10(int a, int b);
void *fn_800C503C(int a, int b, u32 c, int d);

void fn_8004B1A4(GameEntity *e) {
    u8 *h = (u8 *)e;
    u8 *o;
    fn_80129D10(0, 0x46);
    {
        register s16 v __asm__("r0") = 0x708;
        register Game *g __asm__("r11");
        register u32 flags __asm__("r9");
        __asm__ volatile("");
        g = lbl_803381B0;
        *(s16 *)(h + 0xFB0) = v;
        flags = g->flagsAA4;
        if (flags & 0x08000000) {
            *(s16 *)(h + 0xFB0) = 0xE10;
        }
    }
    if (*(u32 *)(h + 0x7FC) == 0) {
        *(u32 *)(h + 0x7FC) = fn_80129D10(0, 0x49);
    }
    if (*(u32 *)(h + 0x834) == 0) {
        o = fn_800C503C(0x105, 3, e->value84, 3);
        *(u32 *)(h + 0x834) = o;
        if (o != 0) {
            *(f32 *)(o + 0x98) = lbl_801F9F68[0];
        }
    }
    if (*(u32 *)(h + 0x838) == 0) {
        o = fn_800C503C(0x105, 3, e->value84, 1);
        *(u32 *)(h + 0x838) = o;
        if (o != 0) {
            *(u32 *)(o + 0xD0) |= 4;
            *(f32 *)(o + 0x98) = lbl_801F9F6C[0];
        }
    }
    if (*(u32 *)(h + 0x83C) == 0) {
        o = fn_800C503C(0x105, 3, e->value84, 8);
        *(u32 *)(h + 0x83C) = o;
        if (o != 0) {
            *(f32 *)(o + 0x98) = lbl_801F9F70[0];
        }
    }
    if (*(u32 *)(h + 0x840) == 0) {
        o = fn_800C503C(0x105, 3, e->value84, 5);
        *(u32 *)(h + 0x840) = o;
        if (o != 0) {
            *(f32 *)(o + 0x98) = lbl_801F9F70[0];
        }
    }
    if (*(u32 *)(h + 0x844) == 0) {
        o = fn_800C503C(0x105, 3, e->value84, 0xF);
        *(u32 *)(h + 0x844) = o;
        if (o != 0) {
            *(f32 *)(o + 0x98) = lbl_801F9F70[0];
        }
    }
    if (*(u32 *)(h + 0x848) == 0) {
        o = fn_800C503C(0x105, 3, e->value84, 0xC);
        *(u32 *)(h + 0x848) = o;
        if (o != 0) {
            *(f32 *)(o + 0x98) = lbl_801F9F70[0];
        }
    }
}
