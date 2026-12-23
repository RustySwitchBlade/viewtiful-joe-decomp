#include "game.h"

void fn_8018A634(void *, s32);

void fn_8018A6A0(void *object, s32 arg1, f32 a, f32 b, f32 c, f32 d, f32 e) {
    register f32 ve __asm__("fr31") = e;
    register f32 vb __asm__("fr27") = b;
    register f32 va __asm__("fr28") = a;
    register f32 vc __asm__("fr30") = c;
    register f32 vd __asm__("fr29") = d;
    volatile u8 *p = (volatile u8 *)object;
    u32 flags8c;
    u32 flags7a8;
    fn_8018A634(object, arg1);
    flags8c = *(volatile u32 *)(p + 0x8C) & ~0x40000;
    flags7a8 = *(volatile u32 *)(p + 0x7A8);
    __asm__ volatile ("" : : "r"(flags8c), "r"(flags7a8));
    *(volatile f32 *)(p + 0x78) = ve;
    flags8c |= 0x40;
    flags7a8 |= 0x20;
    __asm__ volatile ("" : : "r"(flags8c), "r"(flags7a8));
    *(volatile f32 *)(p + 0x60) = va;
    *(volatile f32 *)(p + 0x68) = vc;
    *(volatile f32 *)(p + 0x70) = vd;
    *(volatile f32 *)(p + 0x2D4) = vb;
    *(volatile u32 *)(p + 0x8C) = flags8c;
    *(volatile u32 *)(p + 0x7A8) = flags7a8;
    *(volatile f32 *)(p + 0x64) = vb;
    *(volatile f32 *)(p + 0x80) = ve;
    *(volatile f32 *)(p + 0x7C) = ve;
}
