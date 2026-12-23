#include "game.h"
void* game_memset(void*, int, u32) __asm__("memset");
void fn_8011A244(void);

void fn_800D9AB4(void) {
    register u8 *r3p __asm__("r3");
    register u8 *r9p __asm__("r9");
    register u8 *r11p __asm__("r11");
    r3p = (u8 *)lbl_803381B0;
    game_memset(r3p + 0xA48, 0, 0x28);
    r9p = (u8 *)lbl_803381B0;
    if (*(u8 *)(r9p + 0x158) != 8 &&
        (*(u8 *)(r9p + 0x159) == 0 ||
         (*(u32 *)(r9p + 0x158) & 0xFFFF0000) == 0x00040000 ||
         (*(u32 *)(r9p + 0x158) & 0xFFFF0000) == 0x05010000)) {
        r3p = (u8 *)lbl_803381B0;
        game_memset(r3p + 0x780, 0, 0x2C8);
        r9p = (u8 *)lbl_803381B0;
        *(volatile u32 *)(r9p + 0x9D4) = -1;
        *(volatile u32 *)(r9p + 0x9CC) = -1;
        fn_8011A244();
    }
    r11p = (u8 *)lbl_803381B0;
    {
        u32 first = *(u32 *)(r11p + 0x594);
        if (first != 0) {
            u32 second = *(u32 *)(r11p + 0x598);
            *(volatile u32 *)(r11p + 0x598) = 0;
            *(volatile u32 *)(r11p + 0x580) = first;
            *(volatile u32 *)(r11p + 0x584) = second;
            *(volatile u32 *)(r11p + 0x594) = 0;
        }
    }
}
