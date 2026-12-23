#include "game.h"

typedef struct MenuState {
    s8 next;
    s8 nextArg;
    u8 pad2[0x12];
    s32 entries[8];
    s32 cursor;
} MenuState;

extern MenuState *lbl_80338100;
extern u32 lbl_803381B4;
extern s32 lbl_8026E958[];
void fn_80008264(s8 next, s8 arg);
void fn_80009384(s32);
s32 fn_80009728(s32);
void fn_80129D10(s32, s32);

s32 fn_800086F0(void)
{
    u32 *flags;
    s32 result;

    if (lbl_80338100->cursor == 1 && (u32)(lbl_80338100->entries[2] - 1) <= 1) {
        fn_80008264(4, 0);
        return 0;
    }
    if (lbl_80338100->entries[lbl_80338100->cursor] == -3) {
        fn_80008264(lbl_80338100->cursor == 0 ? 0 : 2, 0);
        return 0;
    }
    fn_80009384(6);
    result = fn_80009728(2);
    if (result == 0) {
        if (lbl_80338100->cursor == 0) {
            fn_80008264(2, 0);
        } else {
            fn_80008264(8, 0);
        }
        return 0;
    }
    if (result == 1) {
        if (lbl_80338100->cursor == 0) {
            fn_80008264(0, 0);
        } else {
            fn_80008264(2, 0);
        }
        return 0;
    }
    if (result == 2) {
        flags = &lbl_803381B4;
        *flags |= 0x82000000;
        return 0;
    }
    if (lbl_8026E958[0] & 0x100) {
        fn_80129D10(1, 6);
        if (lbl_80338100->cursor == 0) {
            fn_80008264(2, 0);
        } else {
            fn_80008264(8, 0);
        }
    }
    return 0;
}
