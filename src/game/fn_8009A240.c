#include "game.h"

void *fn_800C503C(s32, s32, s32, s32);
void fn_800EA618(s32, s32, s32);
void fn_8019D630(void);

void fn_8009A240(void *arg0) {
    f32 temp_f31;
    void *temp_r3;

    temp_r3 = fn_800C503C(0x105, 0, (*(s32 *)((u8 *)arg0 + 0x84)), 0);
    (*(s32 *)((u8 *)arg0 + 0xFE0)) = temp_r3;
    if (temp_r3 != NULL) {
        fn_800EA618(temp_r3 + 0x258, arg0, 0);
        {
            f32 dead = 5.0f; /* pools 5.0f before the 0.0f below */
            (void) dead;
        }
        temp_f31 = 0.0f;
        (*(f32 *)((u8 *)temp_r3 + 0x238)) = temp_f31;
        (*(u16 *)((u8 *)temp_r3 + 0xD4)) = -1;
        (*(f32 *)((u8 *)temp_r3 + 0x98)) = 5.0f;
        fn_8019D630();
        (*(f32 *)((u8 *)temp_r3 + 0x78)) = 3.1415927f;
        (*(f32 *)((u8 *)temp_r3 + 0xB4)) = 128.0f;
        (*(s32 *)((u8 *)temp_r3 + 0x10C)) = 0x01040100;
        __asm__ volatile("" ::: "memory");
        (*(f32 *)((u8 *)temp_r3 + 0xB0)) = temp_f31;
    }
}


void fn_800DD9A0(void *, const void *);
void fn_801A8D30(void *, f32);
s32 fn_800A0740(void *, s32);
void fn_8009A450(void *, s32);
void fn_800FE8C0(void *, s32, s32);
extern const u8 lbl_8021CA34[];

void fn_8009A2F0(void *arg0) {
    u8 *e = (u8 *)arg0;
    u32 flags;
    u8 state;
    s32 globalValue;
    f32 value;

    flags = *(u32 *)(e + 0x8C);
    value = 10000.0f;
    flags &= 0xFFFFF8FF;
    flags |= 0x10100000;
    *(f32 *)(e + 0x2E8) = value;
    flags |= 0x1000;
    *(u32 *)(e + 0x8C) = flags;
    fn_800DD9A0(arg0, lbl_8021CA34);
    fn_801A8D30(arg0, 1.6f);

    state = e[0x95];
    value = 0.0f;
    *(f32 *)(e + 0x70) = value;
    *(f32 *)(e + 0x74) = value;
    *(f32 *)(e + 0x78) = value;
    *(f32 *)(e + 0x7C) = value;
    *(f32 *)(e + 0x80) = value;

    switch (state) {
    case 0:
    case 2:
    case 3:
    case 4:
    case 5:
        fn_800A0740(arg0, 1500);
        fn_8009A450(arg0, 0);
        *(u32 *)(e + 0x7A8) |= 0x10;
        break;
    case 1:
        globalValue = (s8)*((u8 *)lbl_803381B0 + 0xF1);
        if (globalValue <= 0)
            fn_800A0740(arg0, 3000);
        else
            fn_800A0740(arg0, 1500);
        *(u32 *)(e + 0x7A8) |= 0x10;
        break;
    case 7:
        fn_8009A450(arg0, 1);
        fn_800A0740(arg0, 1500);
        break;
    case 9:
        fn_800A0740(arg0, 1000);
        break;
    default:
        fn_800A0740(arg0, 1500);
        break;
    }
    fn_800FE8C0(arg0, 1, e[0x95]);
}
