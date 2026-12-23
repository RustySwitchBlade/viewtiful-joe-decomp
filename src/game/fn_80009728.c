#include "game.h"

typedef struct {
    u8 pad0[3];
    s8 cursor;
} CardMenu;

/* Controller input words at lbl_8026E940. */
typedef struct {
    u8 pad0[0x18];
    u32 pressed;
    u8 pad1C[4];
    u32 repeat;
} PadState;

extern CardMenu *lbl_80338100;
extern PadState lbl_8026E940;

void fn_80009384(s32 n);
s32 fn_80129D10(s32, s32);

/* Creates the sprites of choice list `kind` (0-5) for the current lbl_80338100->cursor and moves the cursor
   within 0..last. Returns the cursor on 0x100, 1 on 0x200 for kind 1, and -1 otherwise. */
s32 fn_80009728(s32 kind)
{
    s32 last = 0;
    s32 result;

    switch (kind) {
    case 0:
        last = 1;
        if (lbl_80338100->cursor == 0) {
            fn_80009384(0xB);
            fn_80009384(0xE);
        } else {
            fn_80009384(0xC);
            fn_80009384(0xD);
        }
        break;
    case 1:
    case 5:
        last = 1;
        if (lbl_80338100->cursor == 0) {
            fn_80009384(0xB);
            fn_80009384(0x10);
        } else {
            fn_80009384(0xC);
            fn_80009384(0xF);
        }
        break;
    case 2:
        last = 2;
        if (lbl_80338100->cursor == 0) {
            fn_80009384(0x17);
            fn_80009384(0xE);
            fn_80009384(0x14);
        } else if (lbl_80338100->cursor == 1) {
            fn_80009384(0x18);
            fn_80009384(0xD);
            fn_80009384(0x14);
        } else {
            fn_80009384(0x18);
            fn_80009384(0xE);
            fn_80009384(0x13);
        }
        break;
    case 3:
        last = 2;
        if (lbl_80338100->cursor == 0) {
            fn_80009384(0x15);
            fn_80009384(0xE);
            fn_80009384(0x12);
        } else if (lbl_80338100->cursor == 1) {
            fn_80009384(0x16);
            fn_80009384(0xD);
            fn_80009384(0x12);
        } else {
            fn_80009384(0x16);
            fn_80009384(0xE);
            fn_80009384(0x11);
        }
        break;
    case 4:
        last = 1;
        if (lbl_80338100->cursor == 0) {
            fn_80009384(0x1C);
            fn_80009384(0x1F);
        } else {
            fn_80009384(0x1D);
            fn_80009384(0x1E);
        }
        break;
    }

    if (lbl_8026E940.pressed & 0x100) {
        fn_80129D10(1, 2);
        result = lbl_80338100->cursor;
        lbl_80338100->cursor = 0;
        return result;
    }
    if (lbl_8026E940.pressed & 0x200) {
        if (kind == 1) {
            fn_80129D10(1, 4);
            lbl_80338100->cursor = 0;
            return 1;
        }
    } else if ((lbl_8026E940.repeat & 0x80008) && kind != 4) {
        if (lbl_80338100->cursor != 0) {
            fn_80129D10(1, 0);
            lbl_80338100->cursor--;
        }
    } else if ((lbl_8026E940.repeat & 0x40004) && kind != 4) {
        if (lbl_80338100->cursor != last) {
            fn_80129D10(1, 0);
            lbl_80338100->cursor++;
        }
    } else if ((lbl_8026E940.repeat & 0x20002) && kind == 4) {
        if (lbl_80338100->cursor != last) {
            fn_80129D10(1, 0);
            lbl_80338100->cursor++;
        }
    } else if ((lbl_8026E940.repeat & 0x10001) && kind == 4) {
        if (lbl_80338100->cursor != 0) {
            fn_80129D10(1, 0);
            lbl_80338100->cursor--;
        }
    }
    return -1;
}
