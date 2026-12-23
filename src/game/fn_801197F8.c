#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct Menu {
    u8 pad0[3];
    u8 busy;
    u8 pad4[0x14 - 0x4];
    s32 items[8];
    s32 index;
} Menu;

extern u8 *lbl_80338100;
extern u8 *lbl_8033822C;
void fn_80009384(s32);
s32 fn_80009728(s32);
void fn_80119B94(s32);
void fn_8011A628(s32, s32);

void fn_801197F8(void)
{
    Menu *menu = (Menu *)lbl_80338100;
    s32 result;
    if (menu->items[menu->index] == -3) {
        fn_8011A628(5, 0);
        return;
    }
    switch ((s8)lbl_8033822C[1]) {
    case 0:
        menu->busy = 1;
        lbl_8033822C[1]++;
    case 1:
        fn_80009384(0x1B);
        result = fn_80009728(1);
        if (result == 0) {
            fn_80119B94((s8)lbl_8033822C[4]);
            fn_8011A628(4, 0);
        } else if (result == 1) {
            fn_8011A628(3, 0);
        }
        break;
    }
}
