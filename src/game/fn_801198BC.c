#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct Menu {
    u8 pad0[0x14];
    s32 items[8];
    s32 index;
} Menu;

extern u8 *lbl_80338100;
extern u8 *lbl_8033822C;
extern u32 lbl_8026E958[];
void fn_80009384(s32);
s32 fn_80129D10(s32, s32);
void fn_8011A628(s32, s32);

void fn_801198BC(void)
{
    Menu *menu = (Menu *)lbl_80338100;
    s32 result;
    if (menu->items[menu->index] == -3) {
        fn_8011A628(5, 0);
        return;
    }
    result = AT(s32, lbl_8033822C, 8);
    if (result == -2) {
        fn_80009384(4);
    } else if (result == -5 || result == -0x80) {
        fn_80009384(3);
    } else if (result == -9 || result == -8) {
        fn_80009384(0x20);
    } else {
        fn_80009384(0x19);
    }
    if (lbl_8026E958[0] & 0x100) {
        fn_80129D10(1, 6);
        fn_8011A628(1, 0);
    }
}
