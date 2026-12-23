#include "game.h"

/* The block of the save image shared by all slots. */
typedef struct SaveCommon {
    u32 sum;
    u32 value4;
    u32 flags8;
    u8 padC[0x400 - 0xC];
} SaveCommon;

/* One save slot, 0x400 bytes. */
typedef struct SaveSlot {
    s64 time;
    u32 sum;
    s8 used;
    u8 number;
    u8 padE[0x400 - 0xE];
} SaveSlot;

/* The 0x8000-byte save image; the common block and the slots are stored twice. */
typedef struct SaveFile {
    u8 header[0x2400];
    SaveCommon common;
    SaveSlot slots[10];
    SaveCommon commonCopy;
    SaveSlot slotCopies[10];
    u8 pad7C00[0x400];
} SaveFile;

typedef struct CardWork {
    u8 pad0[4];
    s32 file4;
    u8 pad8[0x58 - 0x8];
    SaveFile *buffer;
} CardWork;

extern CardWork *lbl_80338100;

void *memcpy(void *, const void *, unsigned int);
s32 fn_8000B844(s32 handle, s32 a, s32 b, s32 c);
u32 fn_80009080(void *data, u32 length);

/* Once the load of file4 is done, fills the save image with a new common block and ten unused slots, each with its
   checksum and its second copy. Returns 1 when that is done and 0 while the file is still loading. */
s32 fn_80008058(void)
{
    SaveFile *file = lbl_80338100->buffer;
    s32 i;

    /* Acts as an if, because the body always returns; the original has the loop, entered at its test. */
    while (fn_8000B844(lbl_80338100->file4, 0, 0, 0) != 1) {
        return 0;
    }
    file->common.flags8 = 0;
    file->common.value4 = 0x19711019;
    file->common.sum = fn_80009080(&file->common, 0x400);
    memcpy(&file->commonCopy, &file->common, sizeof(SaveCommon));
    for (i = 0; i <= 9; i++) {
        file->slots[i].number = i;
        file->slots[i].used = -1;
        file->slots[i].sum = fn_80009080(&file->slots[i], 0x400);
        memcpy(&file->slotCopies[i], &file->slots[i], sizeof(SaveSlot));
    }
    lbl_80338100->file4 = -1;
    return 1;
}
