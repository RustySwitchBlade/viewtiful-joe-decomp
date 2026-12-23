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
extern char lbl_802049A8[];
void fn_80009384(s32);
s32 fn_80009728(s32);
s32 fn_80129D10(s32, s32);
void fn_8011A628(s32, s32);
void fn_80119B30(void);
s32 CARDDeleteAsync(s32, char *, void *);
s32 CARDGetResultCode(void);

static inline s32 item(s32 i) { return ((Menu *)lbl_80338100)->items[i]; }

void fn_8011960C(void)
{
    s32 result;
    s32 a; /* the menu index, then the state passed to fn_8011A628: one variable keeps it in r3 (matching aid) */
    a = ((Menu *)lbl_80338100)->index;
    if (((Menu *)lbl_80338100)->items[a] == -3) {
        a = 5;
        goto set;
    }
    switch (AT(s8, lbl_8033822C, 1)) {
    case 0:
        fn_80009384(2);
        if (lbl_8026E958[0] & 0x100) {
            fn_80129D10(1, 6);
            AT(u8, lbl_80338100, 3) = 1;
            AT(u8, lbl_8033822C, 1)++;
        }
        break;
    case 1:
        fn_80009384(9);
        result = fn_80009728(5);
        if (result == 0) {
            CARDDeleteAsync(AT(s32, lbl_80338100, 0x34), lbl_802049A8, 0);
            AT(u8, lbl_8033822C, 1)++;
        } else if (result == 1) {
            if (AT(s32, lbl_80338100, 8) == 1) {
                a = 3;
set:
                fn_8011A628(a, 0);
            } else {
                fn_80119B30();
            }
        }
        break;
    case 2:
        switch (CARDGetResultCode()) {
        case -1:
            fn_80009384(5);
            break;
        case -5:
        case -0x80:
            AT(u8, lbl_8033822C, 1)++;
            break;
        default:
            fn_80119B30();
            break;
        }
        break;
    case 3:
        fn_80009384(3);
        if (lbl_8026E958[0] & 0x100) {
            fn_80129D10(1, 6);
            fn_80119B30();
        }
        break;
    }
}
