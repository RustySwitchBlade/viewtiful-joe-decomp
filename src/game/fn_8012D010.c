#include "game.h"
void fn_8012D010(void *object, s32 state) {
    u8 *p = (u8 *)object;
    *(u8 *)(p + 0x105E) = 7;
    *(f32 *)(p + 0x2D4) = *(f32 *)(p + 0x188);
    switch (state) {
    case 0: {
        register s32 nine __asm__("r0");
        nine = 9;
        __asm__ volatile ("" : : "r"(nine));
        *(volatile s16 *)(p + 0xA2) = state;
        *(volatile s16 *)(p + 0xA0) = nine;
        return;
    }
    case 1: {
        register s32 zero __asm__("r9");
        register s32 ten __asm__("r0");
        zero = 0;
        __asm__ volatile ("" : : "r"(zero));
        ten = 10;
        __asm__ volatile ("" : : "r"(ten));
        *(volatile s16 *)(p + 0xA0) = ten;
        *(volatile s16 *)(p + 0xA2) = zero;
        return;
    }
    case 2: {
        register s32 ten __asm__("r9");
        register s32 one __asm__("r0");
        ten = 10;
        __asm__ volatile ("" : : "r"(ten));
        one = 1;
        __asm__ volatile ("" : : "r"(one));
        *(volatile s16 *)(p + 0xA2) = one;
        *(volatile s16 *)(p + 0xA0) = ten;
        return;
    }
    case 3: {
        register s32 one __asm__("r9");
        register s32 nine __asm__("r0");
        one = 1;
        __asm__ volatile ("" : : "r"(one));
        nine = 9;
        __asm__ volatile ("" : : "r"(nine));
        *(volatile s16 *)(p + 0xA0) = nine;
        *(volatile s16 *)(p + 0xA2) = one;
        return;
    }
    }
}
