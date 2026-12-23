#include "game.h"

/* Memory-card file select / load state machine (one step per frame; returns 1 when it closes).
   lbl_80338100: card work (CardMenu). lbl_8033822C: the 16-byte menu state (lbl_802D0C00).
   lbl_802D0C20: the 0x8000-byte save image: 0x40 header, 0x27C0 of texture data
   ("data/cardtex.dat" is read to +0x40), then ten 0x400-byte slots at +0x2800 (lbl_802D3420).
   Field names are descriptive guesses; offsets are from the assembly. */

#define SAVE_SIZE 0x8000 /* the whole save image, as read from and written to the card */

typedef struct SaveSlot {
    /* 8-byte alignment is needed for the match (`flags10 |= 0xFFFF` must address as base+index
       then +0x2810, which GCC only does when the struct is more aligned than the field), so some
       member is a 64-bit type; which one is not known. */
    s64 time0;
    u32 sum;
    s8 used;
    u8 number;
    u8 padE[2];
    u32 flags10;
    u8 pad14[0x400 - 0x14];
} SaveSlot;

typedef struct SaveSlots {
    SaveSlot slot[10];
} SaveSlots;

typedef struct SaveFile {
    u8 header[0x40];
    u8 texture[0x27C0];
    SaveSlots slots;
    u8 rest[0x3000];
} SaveFile;

typedef struct CardMenu {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 busy;
    s32 file4;
    s32 op8;
    u8 padC[2];
    s16 wordE;
    u8 pad10[4];
    s32 items[8];
    s32 index;
    u8 pad38[0x58 - 0x38];
    SaveFile *buffer;
    u8 pad5C[0x68 - 0x5C];
    s32 slot;
} CardMenu;

typedef struct CardState {
    s8 state;
    s8 step;
    u8 pad2[2];
    s8 cursor;
    s8 scroll;
    u8 pad6[2];
    s32 result;
    f32 position;
} CardState;

extern CardMenu *lbl_80338100;
extern CardState *lbl_8033822C;
extern SaveFile lbl_802D0C20;
extern u32 lbl_8026E958[];
extern u32 lbl_8026E960[];
extern u32 lbl_803381B4;

/* Both with their builtin prototypes: memset(p, 0, const) then goes through clear_storage, which
   emits the unprototyped call (`crclr`) and keeps the address in a register; memcpy with a
   constant size is expanded inline as the 24-bytes-a-pass copy loop. */
void *memset(void *, int, unsigned int);
void *memcpy(void *, const void *, unsigned int);
void fn_8011B8BC(s32);
u32 fn_80009080(void *, u32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
s32 fn_800E2A20(s32);
s32 CARDUnmount(s32);
void fn_80119B30(void);
s32 fn_80007A40(void);
s32 fn_80007A84(void);
s32 fn_80007AC8(void);
void fn_8011A628(s32, s32);
s32 fn_80129D10(s32, s32);
void fn_80119B94(s32);
void fn_8011A15C(void);
void fn_80119788(void);
void fn_801198BC(void);
void fn_80119984(void);
void fn_8011960C(void);
void fn_801197F8(void);
void fn_801193A0(void);
void fn_8011930C(void);
s32 fn_8000AC3C(const char *, void *, s32);
s32 fn_80008058(void);
s32 fn_80008F38(s32);
void fn_8011A63C(s32);
void fn_8011A884(SaveSlot *, s32, f32);
void fn_800D868C(void);
void fn_800E3380(void (*)(void));

s32 fn_8011828C(void)
{
    SaveFile *buffer = lbl_80338100->buffer;
    s32 i;
    s32 next;
    s32 result;
    f32 target;

    fn_8011B8BC(0);
    switch (lbl_8033822C->state) {
    case 0:
        memset(&lbl_802D0C20, 0, SAVE_SIZE);
        lbl_80338100->slot = 0;
        for (i = 0; i <= 9; i++) {
            lbl_802D0C20.slots.slot[i].used = -1;
            lbl_802D0C20.slots.slot[i].number = i;
            lbl_802D0C20.slots.slot[i].sum = fn_80009080(&lbl_802D0C20.slots.slot[i], 0x400);
        }
        /* if/else, not `busy = index == 1`: the original branches (cmpwi/beq/li) */
        if (lbl_80338100->index == 1) lbl_80338100->busy = 1; else lbl_80338100->busy = 0;
        lbl_8033822C->state = 13;
        break;
    case 1:
        if (lbl_8033822C->step == 0) {
            if (lbl_80338100->index != -1) {
                fn_8011A628(0, 0);
                break;
            }
            fn_800E28FC(0, 0, 0xFF, 10, 0);
            lbl_8033822C->step++;
        } else if (fn_800E2A20(0) != 0) {
            CARDUnmount(0);
            CARDUnmount(1);
            fn_800E28FC(0, 0xFF, 0, 10, 0);
            fn_80119B30();
            return 1;
        }
        break;
    case 2:
        result = fn_80007A40();
        lbl_8033822C->result = result;
        switch (result) {
        case 0:
            break;
        case 1:
            lbl_80338100->slot = 0;
            fn_8011A628(12, 0);
            break;
        case 2:
        case -4:
        case -7:
        case -8:
        case -9:
        case -10:
        case -11:
        case -12:
        case -14:
            fn_8011A628(3, 0);
            memcpy(&lbl_802D0C20.slots, &lbl_80338100->buffer->slots, sizeof(SaveSlots));
            lbl_8033822C->position = 0.0f;
            lbl_8033822C->scroll = 0;
            lbl_8033822C->cursor = 0;
            break;
        case -2:
        case -5:
        case -128:
            fn_8011A628(6, 0);
            break;
        case -3:
            fn_8011A628(5, 0);
            break;
        case -6:
        case -13:
            fn_8011A628(7, 0);
            break;
        case -50:
            fn_8011A628(8, 0);
            break;
        }
        break;
    case 3:
        if (lbl_80338100->items[lbl_80338100->index] == -3) {
            fn_8011A628(5, 0);
            break;
        }
        if (lbl_8026E960[0] & 0x90009) {
            lbl_8033822C->cursor--;
            if (lbl_8033822C->cursor < 0) {
                lbl_8033822C->cursor = 0;
            } else {
                fn_80129D10(1, 0);
            }
        } else if (lbl_8026E960[0] & 0x60006) {
            lbl_8033822C->cursor++;
            if (lbl_8033822C->cursor > 9) {
                lbl_8033822C->cursor = 9;
            } else {
                fn_80129D10(1, 0);
            }
        }
        if (lbl_8033822C->scroll < lbl_8033822C->cursor && lbl_8033822C->cursor - lbl_8033822C->scroll > 3) {
            lbl_8033822C->scroll++;
        } else if (lbl_8033822C->scroll > lbl_8033822C->cursor) {
            lbl_8033822C->scroll = lbl_8033822C->cursor;
        }
        target = -(lbl_8033822C->scroll * 86.0f);
        if (target > lbl_8033822C->position) {
            lbl_8033822C->position += 36.0f;
            if (target < lbl_8033822C->position) lbl_8033822C->position = target;
        } else if (target < lbl_8033822C->position) {
            lbl_8033822C->position -= 36.0f;
            if (target > lbl_8033822C->position) lbl_8033822C->position = target;
        }
        if ((lbl_8026E958[0] & 0x100) && lbl_8033822C->position == target) {
            lbl_80338100->slot = lbl_8033822C->cursor;
            if (lbl_802D0C20.slots.slot[lbl_8033822C->cursor].used < 0) {
                fn_80129D10(1, 2);
                fn_80119B94(lbl_8033822C->cursor);
                fn_8011A628(4, 0);
            } else {
                fn_80129D10(1, 2);
                fn_8011A628(9, 0);
            }
        } else if (lbl_8026E958[0] & 0x200) {
            fn_80129D10(1, 4);
            fn_8011A628(1, 0);
        }
        break;
    case 4:
        result = fn_80007AC8();
        lbl_8033822C->result = result;
        switch (result) {
        case 0:
            break;
        case 1:
            memcpy(&lbl_802D0C20.slots.slot[lbl_80338100->slot], &lbl_80338100->buffer->slots.slot[lbl_80338100->slot], sizeof(SaveSlot));
            lbl_802D0C20.slots.slot[lbl_80338100->slot].flags10 |= 0xFFFF;
            fn_8011A15C();
            fn_8011A628(3, 0);
            break;
        case 2:
        case -2:
        case -4:
        case -5:
        case -7:
        case -8:
        case -9:
        case -10:
        case -11:
        case -12:
        case -14:
        case -128:
            fn_8011A628(6, 0);
            break;
        case -3:
            fn_8011A628(5, 0);
            break;
        case -6:
        case -13:
            fn_8011A628(7, 0);
            break;
        case -50:
            fn_8011A628(8, 0);
            break;
        }
        break;
    case 5:
        fn_80119788();
        break;
    case 6:
        fn_801198BC();
        break;
    case 7:
        fn_80119984();
        break;
    case 8:
        fn_8011960C();
        break;
    case 9:
        fn_801197F8();
        break;
    case 10:
        fn_801193A0();
        break;
    case 11:
        if (lbl_80338100->items[lbl_80338100->index] == -3) {
            fn_8011A628(5, 0);
            break;
        }
        if (lbl_8033822C->step == 0) {
            memset(buffer, 0, SAVE_SIZE);
            lbl_80338100->file4 = fn_8000AC3C("data/cardtex.dat", lbl_802D0C20.texture, 1);
            lbl_8033822C->step++;
        } else if (fn_80008058() != 0) {
            fn_8011A628(2, 0);
        }
        break;
    case 12:
        for (i = lbl_80338100->slot; i <= 9; i = next) {
            if (fn_80008F38(i) == 0) {
                lbl_80338100->slot = i;
                fn_8011A628(10, 0);
                break;
            }
            /* Matching aid: the next index is computed before the copy and assigned after it
               (`addi r3,r31,1` ... `mr r31,r3`), which also keeps the loop from being
               strength-reduced. A plain `i++` does neither. */
            next = i + 1;
            memcpy(&lbl_802D0C20.slots.slot[i], &lbl_80338100->buffer->slots.slot[i], sizeof(SaveSlot));
        }
        if (i == 10) {
            lbl_8033822C->position = 0.0f;
            lbl_8033822C->scroll = 0;
            lbl_8033822C->cursor = 0;
            fn_8011A628(3, 0);
        }
        break;
    case 13:
        fn_8011930C();
        break;
    }
    fn_8011A63C(0);
    for (i = 0; i <= 9; i++) {
        if (lbl_8033822C->state != 0 && lbl_8033822C->state != 1 && lbl_8033822C->state != 13) {
            fn_8011A884(&lbl_802D0C20.slots.slot[i], i == lbl_8033822C->cursor, i * 86.0f + lbl_8033822C->position);
        }
    }
    lbl_80338100->wordE = 0;
    return 0;
}

/* Second version of the menu above, with the index passed in: only a used slot can be picked, and picking
   one continues in fn_800D868C (state 4). Returns 1 when it closes. */
s32 fn_80118BC0(s32 index)
{
    s32 i;
    s32 next;
    s32 result;
    f32 target;

    fn_8011B8BC(0);
    lbl_80338100->index = index;
    switch (lbl_8033822C->state) {
    case 0:
        if (lbl_8033822C->step == 0) {
            lbl_80338100->slot = 0;
            memset(&lbl_802D0C20, 0, SAVE_SIZE);
            for (i = 0; i <= 9; i++) {
                lbl_802D0C20.slots.slot[i].number = i;
                lbl_802D0C20.slots.slot[i].used = -1;
                lbl_802D0C20.slots.slot[i].sum = fn_80009080(&lbl_802D0C20.slots.slot[i], 0x400);
            }
            memset(lbl_80338100->buffer, 0, SAVE_SIZE);
            lbl_80338100->file4 = fn_8000AC3C("data/cardtex.dat", lbl_802D0C20.texture, 1);
            lbl_8033822C->step++;
        } else if (fn_80008058() != 0) {
            fn_8011A628(2, 0);
        }
        break;
    case 2:
        result = fn_80007A84();
        lbl_8033822C->result = result;
        switch (result) {
        case 0:
            break;
        case 1:
            fn_8011A628(12, 0);
            break;
        case 2:
        case -4:
        case -7:
        case -8:
        case -9:
        case -10:
        case -11:
        case -12:
        case -14:
            fn_8011A628(3, 0);
            lbl_8033822C->position = 0.0f;
            lbl_8033822C->scroll = 0;
            lbl_8033822C->cursor = 0;
            break;
        case -2:
        case -5:
        case -128:
            fn_8011A628(6, 0);
            break;
        case -3:
            fn_8011A628(5, 0);
            break;
        case -6:
        case -13:
            fn_8011A628(7, 0);
            break;
        case -50:
            fn_8011A628(8, 0);
            break;
        }
        break;
    case 1:
        if (lbl_8033822C->step == 0) {
            CARDUnmount(0);
            CARDUnmount(1);
            fn_800E28FC(0, 0, 0xFF, 10, 0);
            lbl_8033822C->step++;
        } else if (fn_800E2A20(0) != 0) {
            fn_800E28FC(0, 0xFF, 0, 10, 0);
            fn_80119B30();
            return 1;
        }
        break;
    case 3:
        if (lbl_80338100->items[lbl_80338100->index] == -3) {
            fn_8011A628(5, 0);
            break;
        }
        if (lbl_8026E960[0] & 0x90009) {
            lbl_8033822C->cursor--;
            if (lbl_8033822C->cursor < 0) {
                lbl_8033822C->cursor = 0;
            } else {
                fn_80129D10(1, 0);
            }
        } else if (lbl_8026E960[0] & 0x60006) {
            lbl_8033822C->cursor++;
            if (lbl_8033822C->cursor > 9) {
                lbl_8033822C->cursor = 9;
            } else {
                fn_80129D10(1, 0);
            }
        }
        if (lbl_8033822C->scroll < lbl_8033822C->cursor && lbl_8033822C->cursor - lbl_8033822C->scroll > 3) {
            lbl_8033822C->scroll++;
        } else if (lbl_8033822C->scroll > lbl_8033822C->cursor) {
            lbl_8033822C->scroll = lbl_8033822C->cursor;
        }
        target = -(lbl_8033822C->scroll * 86.0f);
        if (target > lbl_8033822C->position) {
            lbl_8033822C->position += 36.0f;
            if (target < lbl_8033822C->position) lbl_8033822C->position = target;
        } else if (target < lbl_8033822C->position) {
            lbl_8033822C->position -= 36.0f;
            if (target > lbl_8033822C->position) lbl_8033822C->position = target;
        }
        if ((lbl_8026E958[0] & 0x100) && lbl_8033822C->position == target) {
            lbl_80338100->slot = lbl_8033822C->cursor;
            if (lbl_802D0C20.slots.slot[lbl_8033822C->cursor].used < 0) {
                fn_80129D10(1, 6);
            } else {
                fn_80129D10(1, 11);
                fn_8011A628(4, 0);
            }
        } else if (lbl_8026E958[0] & 0x200) {
            fn_80129D10(1, 4);
            fn_8011A628(1, 0);
        }
        break;
    case 4:
        if (lbl_8033822C->step == 0) {
            fn_800E28FC(0, 0, 0xFF, 60, 0);
            lbl_8033822C->step++;
        } else if (fn_800E2A20(0) != 0) {
            u32 *flags = &lbl_803381B4; /* matching aid: the address is taken before the two stores */
            ((s8 *)lbl_803381B0)[0xD8] = -1;
            ((s8 *)lbl_803381B0)[0xD9] = -1;
            *flags |= 0x800000;
            fn_800E3380(fn_800D868C);
        }
        break;
    case 5:
        fn_80119788();
        break;
    case 6:
        fn_801198BC();
        break;
    case 7:
        fn_80119984();
        break;
    case 8:
        fn_8011960C();
        break;
    case 9:
        fn_801193A0();
        break;
    case 10:
    case 11:
    case 13:
        break;
    case 12:
        for (i = lbl_80338100->slot; i <= 9; i = next) {
            if (fn_80008F38(i) == 0) {
                lbl_80338100->slot = i;
                fn_8011A628(9, 0);
                break;
            }
            /* Matching aid: see fn_8011828C. */
            next = i + 1;
            memcpy(&lbl_802D0C20.slots.slot[i], &lbl_80338100->buffer->slots.slot[i], sizeof(SaveSlot));
        }
        if (i == 10) {
            fn_8011A628(3, 0);
            lbl_80338100->slot = 0;
            lbl_8033822C->position = 0.0f;
            lbl_8033822C->scroll = 0;
            lbl_8033822C->cursor = 0;
            lbl_80338100->slot = 0;
        }
        break;
    }
    fn_8011A63C(1);
    for (i = 0; i <= 9; i++) {
        if (lbl_8033822C->state != 0 && lbl_8033822C->state != 1 && lbl_8033822C->state != 13) {
            fn_8011A884(&lbl_802D0C20.slots.slot[i], i == lbl_8033822C->cursor, i * 86.0f + lbl_8033822C->position);
        }
    }
    lbl_80338100->wordE = 0;
    return 0;
}
