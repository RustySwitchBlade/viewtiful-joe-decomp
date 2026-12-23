#include "game.h"

void fn_800FE8C0(s32, u8, s32);
void fn_80110B7C(s32);
void fn_80110BF0(s32, s32, s32, f32, f32, f32, f32, s32);
void fn_801112FC(s32);
void fn_8011142C(s32);
void fn_8011172C(s32);
void fn_80129D10(s32, s32);
s32 fn_8012A0C4(s32, s32);
void fn_8018A220(s32, s32, s32, f32, f32, f32);
extern u8 lbl_8026E940[];

void fn_80110668(void *arg0) {
    u8 *base = lbl_8026E940;
    u8 *e = arg0;
    u8 st;

    st = e[0x92];
    switch (st) {
    case 0:
        fn_8011172C(arg0);
        fn_801112FC(arg0);
        fn_8011142C(arg0);
        e[0x93] = st;
        *(f32 *)(e + 0xA4) = 0.0f;
        e[0x92]++;
    case 1:
        if (*(s32 *)(base + 0x18) & 0xF000F) {
            s32 c;
            fn_80129D10(0, 0x64);
            c = e[0x93] + 1;
            e[0x93] = c;
            if ((u8) c > 1U) {
                e[0x93] = 0U;
            }
        }
        switch (e[0x93]) {
        case 0:
            if (*(s32 *)(base + 0x18) & 0x200) {
                fn_80129D10(0, 0x64);
                e[0x93] = 1U;
            }
            fn_80110BF0(arg0, 0, 6, 255.0f, 128.0f, 255.0f, 255.0f, 0);
            fn_80110BF0(arg0, 6, 6, 255.0f, 255.0f, 255.0f, 255.0f, 1);
            if (*(s32 *)(base + 0x18) & 0x100) {
                fn_80110B7C(arg0);
                fn_80129D10(0, 0x86);
                e[0x92] = 3U;
            }
            break;
        case 1:
            fn_80110BF0(arg0, 0, 6, 255.0f, 255.0f, 255.0f, 255.0f, 1);
            fn_80110BF0(arg0, 6, 6, 255.0f, 128.0f, 255.0f, 255.0f, 0);
            if (*(s32 *)(base + 0x18) & 0x100) {
                fn_80110B7C(arg0);
                fn_80129D10(0, 0xBC);
                e[0x92] = 2U;
            }
            if (*(s32 *)(base + 0x18) & 0x200) {
                fn_80129D10(0, 0x86);
                e[0x92] = 4U;
                return;
            }
            break;
        }
        break;
    case 2:
        if (fn_8012A0C4(0, 0xBC) == 0) {
            u32 *flags = &lbl_803381B4;
            *flags |= 0x08000000;
        }
        break;
    case 3:
        if (fn_8012A0C4(0, 0x86) == 0) {
            u32 *flags = &lbl_803381B4;
            *flags = (*flags | 0x200000) & 0xFFF7FFFF;
            fn_8018A220(8, 2, 0, 0.0f, 0.0f, 0.0f);
        }
        break;
    case 4:
        fn_800FE8C0(arg0, e[0x90], 1);
        fn_80110B7C(arg0);
        break;
    }
}
