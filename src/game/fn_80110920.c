#include "types.h"

/* Controller input words. */
typedef struct PadState {
    u8 pad0[0x18];
    u32 pressed;
} PadState;

typedef struct Menu {
    u8 pad0[0x90];
    u8 value90;
    u8 pad91;
    u8 state;
    u8 cursor;
    u8 pad94[0xA4 - 0x94];
    f32 angle;
} Menu;

extern PadState lbl_8026E940;

void fn_800FE8C0(Menu *, s32, s32);
void fn_80110B7C(Menu *);
void fn_80110BF0(Menu *, s32, s32, f32, f32, f32, f32, s32);
void fn_801112FC(Menu *);
void fn_8011142C(Menu *);
void fn_80111544(Menu *);
s32 fn_80129D10(s32, s32);
s32 fn_8012A0C4(s32, s32);

/* Steps a menu with two choices: sets it up, tints and bobs the six sprites of the choice the cursor is on, and leaves
   through state 2 or 3 when input bit 0x100 is pressed. */
void fn_80110920(Menu *menu)
{
    PadState *pad = &lbl_8026E940;
    u8 state = menu->state;

    switch (state) {
    case 0:
        fn_80111544(menu);
        fn_801112FC(menu);
        fn_8011142C(menu);
        menu->cursor = state;
        menu->angle = 0.0f;
        menu->state++;
        /* fallthrough */
    case 1:
        if (pad->pressed & 0xF000F) {
            fn_80129D10(0, 0x64);
            if (++menu->cursor > 1) {
                menu->cursor = 0;
            }
        }
        switch (menu->cursor) {
        case 0:
            if (pad->pressed & 0x200) {
                fn_80129D10(0, 0x64);
                menu->cursor = 1;
            }
            fn_80110BF0(menu, 0, 6, 255.0f, 128.0f, 255.0f, 255.0f, 0);
            fn_80110BF0(menu, 6, 6, 255.0f, 255.0f, 255.0f, 255.0f, 1);
            if (pad->pressed & 0x100) {
                fn_80110B7C(menu);
                fn_80129D10(0, 0x29);
                fn_80129D10(0, 0x58);
                menu->state = 3;
            }
            break;
        case 1:
            fn_80110BF0(menu, 0, 6, 255.0f, 255.0f, 255.0f, 255.0f, 1);
            fn_80110BF0(menu, 6, 6, 255.0f, 128.0f, 255.0f, 255.0f, 0);
            if (pad->pressed & 0x100) {
                fn_80129D10(0, 0x86);
                menu->state = 2;
            }
            break;
        }
        break;
    case 2:
        fn_800FE8C0(menu, menu->value90, 3);
        fn_80110B7C(menu);
        break;
    case 3:
        if (fn_8012A0C4(0, 0x58) == 0 && fn_8012A0C4(0, 0x29) == 0) {
            fn_800FE8C0(menu, menu->value90, 4);
        }
        break;
    }
}
