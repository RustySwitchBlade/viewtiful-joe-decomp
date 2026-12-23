#include "game.h"

/* One save slot, 0x400 bytes. */
typedef struct SaveSlot {
    s64 time;
    u32 sum;
    s8 valueC;
    u8 number;
    u8 padE[0x400 - 0xE];
} SaveSlot;

/* The 0x8000-byte save image; the common block and the slots are stored twice. */
typedef struct SaveFile {
    u8 header[0x2400];
    u8 common[0x400];
    SaveSlot slots[10];
    u8 commonCopy[0x400];
    SaveSlot slotCopies[10];
    u8 pad7C00[0x400];
} SaveFile;

typedef struct CARDFileInfo {
    s32 chan;
    s32 fileNo;
    s32 offset;
    s32 length;
    u16 iBlock;
} CARDFileInfo;

typedef struct CardMenu {
    u8 pad0[3];
    u8 busy;
    u8 pad4[0x14 - 4];
    s32 items[8]; /* CARD results by channel */
    s32 chan;
    u8 pad38[0x44 - 0x38];
    CARDFileInfo fileInfo;
    SaveFile *buffer;
    u8 pad5C[0x68 - 0x5C];
    s32 slot;
} CardMenu;

typedef struct CardState {
    s8 state;
    s8 step;
} CardState;

typedef void (*CARDCallback)(s32 chan, s32 result);

extern CardMenu *lbl_80338100;
extern CardState *lbl_8033822C;
extern u32 lbl_8026E958[];

void *memcpy(void *, const void *, unsigned int);
u32 fn_80009080(void *, u32);
void fn_80009384(s32);
s32 fn_80009728(s32);
void fn_80119B30(void);
void fn_80119F50(void);
void fn_8011A628(s32, s32);
s32 fn_80129D10(s32, s32);
s32 CARDWriteAsync(CARDFileInfo *file, void *buffer, s32 length, s32 offset, CARDCallback callback);
s32 CARDGetResultCode(s32 chan);

/* One step of blanking a save slot: marks the current slot unused (valueC = -1), renews its checksum and its
   second copy, and writes the whole save image to the card. Goes to state 5 if the card is gone. */
void fn_801193A0(void)
{
    SaveFile *file = lbl_80338100->buffer;
    s32 chan = lbl_80338100->chan;
    s32 result;

    if (lbl_80338100->items[chan] == -3) { /* CARD_RESULT_NOCARD */
        fn_8011A628(5, 0);
        return;
    }
    switch (lbl_8033822C->step) {
    case 0:
        lbl_80338100->busy = 1;
        lbl_8033822C->step++;
        /* fall through */
    case 1:
        fn_80009384(0x1A);
        result = fn_80009728(5);
        if (result == -1) {
            break;
        }
        if (result == 0) {
            fn_80119F50();
            file->slots[lbl_80338100->slot].number = lbl_80338100->slot;
            file->slots[lbl_80338100->slot].valueC = -1;
            file->slots[lbl_80338100->slot].sum = fn_80009080(&file->slots[lbl_80338100->slot], 0x400);
            memcpy(&file->slotCopies[lbl_80338100->slot], &file->slots[lbl_80338100->slot], sizeof(SaveSlot));
            CARDWriteAsync(&lbl_80338100->fileInfo, lbl_80338100->buffer, 0x8000, 0, 0);
            lbl_8033822C->step++;
        } else if (result == 1) {
            lbl_80338100->slot++;
            fn_8011A628(0xC, 0);
        }
        break;
    case 2:
        result = CARDGetResultCode(chan);
        switch (result) {
        case -1:
            fn_80009384(5);
            break;
        case 0:
            lbl_80338100->slot = 0;
            fn_8011A628(2, 0);
            break;
        default:
            lbl_8033822C->step++;
            break;
        }
        break;
    case 3:
        fn_80009384(0x19);
        if (lbl_8026E958[0] & 0x100) {
            fn_80129D10(1, 6);
            fn_80119B30();
        }
        break;
    }
}
