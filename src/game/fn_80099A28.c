#include "game.h"

void fn_800A3E34(void *, s32, s32, s32, s32, s32);
s32 fn_800F47C8(s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);
extern f32 lbl_801FE708;

void fn_80099A28(void *arg0) {
    u8 *entity = (u8 *)arg0;
    s32 flags;
    s32 spawned;

    fn_800A3E34(arg0, 30000, 1, 0, 0, 0);
    flags = *(s32 *)(entity + 0x8C);
    flags &= ~(7 << 8);
    flags &= ~(3 << 12);
    flags |= 0x10110000;
    *(s32 *)(entity + 0x8C) = flags;
    spawned = fn_800F47C8(-1, 0x40007, 0xC0, 0, 0xFF, 0x202, 0,
                          0.0f, *(f32 *)(entity + 0x60),
                          *(f32 *)(entity + 0x64), *(f32 *)(entity + 0x68));
    *(s32 *)(entity + 0x1060) = spawned;
    *(GameVec3 *)(entity + 0x7AC) = *(GameVec3 *)(entity + 0x60);
    *(u8 *)(entity + 0x90) += 1;
}

void fn_80099AE4(void) {
}

void *memset(void *, s32, u32);
s32 fn_800E9730(void *, void *, s32, s32);
s32 fn_80129D10(s32, s32);
s32 fn_8019D630(void);
s32 fn_800FE8C0(void *, s32, s32);
extern const f32 lbl_80338160;

void fn_80099AE8(void *arg0) {
    u8 *e = (u8 *)arg0;
    f32 zero[3];
    s32 state;
    s8 random;

    memset(zero, 0, 12);
    state = e[0x92];
    switch (state) {
    case 0:
        fn_80129D10(1, 12);
        *(u32 *)(e + 0xA14) |= 0x40000000;
        e[0x92]++;
    case 1:
        zero[1] = -lbl_80338160;
        *(f32 *)(e + 0x64) += zero[1];
        fn_800E9730(*(void **)(e + 0x304), zero, 1, 0);
        if (*(f32 *)(e + 0x64) <= *(f32 *)(e + 0x7B0) - 30.0f) {
            *(f32 *)(e + 0xA4) = 0.0f;
            *(f32 *)(e + 0x64) = *(f32 *)(e + 0x7B0) - 30.0f;
            e[0x92]++;
        }
        return;
    case 2:
        { f32 dt = lbl_80338160; __asm__ volatile("" ::: "memory"); *(f32 *)(e + 0xA4) += dt; }
        random = (s8)fn_8019D630() % 2;
        *(f32 *)(e + 0x6C) = (f32)random * 3.1415927f / 180.0f;
        if (*(f32 *)(e + 0xA4) > 30.0f) {
            *(f32 *)(e + 0x6C) = 0.0f;
            fn_800FE8C0(arg0, 1, 2);
        }
        return;
    }
}
