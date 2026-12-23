#include "game.h"

typedef void (*CARDCallback)(s32 chan, s32 result);

typedef struct CARDFileInfo {
    s32 chan;
    s32 fileNo;
    s32 offset;
    s32 length;
    u16 iBlock;
    u16 pad12;
} CARDFileInfo;

/* The block of the save image shared by all slots. */
typedef struct SaveCommon {
    u32 sum;
    u8 pad4[4];
    union {
        u32 word;
        struct {
            u16 high;
            u16 low;
        } half;
    } flags8;
    u8 valueC;
    u8 valueD;
} SaveCommon;

/* The 0x8000-byte save image. */
typedef struct SaveFile {
    u8 pad0[0x2400];
    SaveCommon common;
} SaveFile;

typedef struct CardWork {
    s8 state0;
    s8 step;
    u8 pad2[0xA];
    s16 valueC;
    u8 padE[0x6];
    s32 mountResult[2];
    s32 slotState[2];
    u8 pad24[0x10];
    s32 chan;
    s32 fileNo;
    s32 freeBytes;
    s32 freeFiles;
    CARDFileInfo file;
    SaveFile *buffer;
    void *workArea;
    void *stat;
} CardWork;

typedef struct SaveWork {
    u8 pad0[0xD4];
    u32 valueD4;
} SaveWork;

#define WORK ((SaveWork *)lbl_803381B0)

extern CardWork *lbl_80338100;
extern const char lbl_801F6E38[];

s32 CARDMountAsync(s32 chan, void *workArea, CARDCallback detach, CARDCallback attach);
s32 CARDGetResultCode(s32 chan);
s32 CARDCheck(s32 chan);
s32 CARDOpen(s32 chan, const char *name, CARDFileInfo *file);
s32 CARDReadAsync(CARDFileInfo *file, void *buffer, s32 length, s32 offset, CARDCallback callback);
s32 CARDFreeBlocks(s32 chan, s32 *bytes, s32 *files);
s32 CARDGetStatus(s32 chan, s32 fileNo, void *stat);
void fn_80008264(s8 state, s8 step);
s32 fn_80008E1C(void);
s32 fn_80009050(void);
s32 fn_800090C0(s32 chan, s32 result);
s32 fn_800092BC(s32 chan, s32 arg);

/* Runs one step of the memory card sequence that mounts the card, opens the save file and reads it, then copies
   the flags of its common block to the game. Without a file it checks the free space instead. fn_80008264 sets
   state0 and step; failed card calls go to fn_800090C0. Always returns 0. */
s32 fn_80008360(void)
{
    s32 result;

    if (fn_800092BC(lbl_80338100->chan, 1) != 0) {
        return 0;
    }
    switch (lbl_80338100->step) {
    case 0:
        result = lbl_80338100->mountResult[lbl_80338100->chan];
        if (result == 0) {
            CARDMountAsync(lbl_80338100->chan, lbl_80338100->workArea, 0, 0);
            lbl_80338100->step++;
        } else {
            fn_800090C0(lbl_80338100->chan, result);
        }
        break;
    case 1:
        result = CARDGetResultCode(lbl_80338100->chan);
        if (result == -6 || result == 0) {
            lbl_80338100->slotState[0] = -1;
            CARDCheck(lbl_80338100->chan);
            lbl_80338100->step++;
        } else {
            fn_800090C0(lbl_80338100->chan, result);
        }
        break;
    case 2:
        result = CARDGetResultCode(lbl_80338100->chan);
        if (result == 0) {
            lbl_80338100->step++;
        } else {
            fn_800090C0(lbl_80338100->chan, result);
        }
        break;
    case 3:
        result = CARDOpen(lbl_80338100->chan, lbl_801F6E38, &lbl_80338100->file);
        switch (result) {
        case -4:
            lbl_80338100->freeBytes = lbl_80338100->freeFiles = 0;
            lbl_80338100->step++;
            break;
        case 0:
            lbl_80338100->fileNo = lbl_80338100->file.fileNo;
            lbl_80338100->step += 2;
            break;
        default:
            fn_800090C0(lbl_80338100->chan, result);
            break;
        }
        break;
    case 4:
        result = CARDFreeBlocks(lbl_80338100->chan, &lbl_80338100->freeBytes, &lbl_80338100->freeFiles);
        if (result == 0) {
            if (lbl_80338100->freeBytes < 0x8000 || lbl_80338100->freeFiles <= 0) {
                fn_80008264(5, 0);
            } else {
                lbl_80338100->slotState[lbl_80338100->chan] = 2;
                fn_80008264(4, 0);
            }
        } else {
            fn_800090C0(lbl_80338100->chan, result);
        }
        break;
    case 5:
        result = CARDGetStatus(lbl_80338100->chan, lbl_80338100->fileNo, lbl_80338100->stat);
        if (result == 0) {
            if (!fn_80009050()) {
                fn_80008264(7, 0);
            } else {
                CARDReadAsync(&lbl_80338100->file, lbl_80338100->buffer, 0x8000, 0, 0);
                lbl_80338100->step++;
            }
        } else {
            fn_800090C0(lbl_80338100->chan, result);
        }
        break;
    case 6:
        result = CARDGetResultCode(lbl_80338100->chan);
        if (result == 0) {
            if (!fn_80008E1C()) {
                fn_80008264(7, 0);
            } else {
                SaveFile *file = lbl_80338100->buffer;

                WORK->valueD4 |= file->common.flags8.half.low;
                if (lbl_80338100->valueC == 0) {
                    if (file->common.valueD == 0) {
                        u32 *flags = &lbl_803381B4;
                        *flags |= 0x04000000;
                    } else {
                        u32 *flags = &lbl_803381B4;
                        *flags &= ~0x04000000;
                    }
                    if (file->common.valueC == 0) {
                        u32 *flags = &lbl_803381B4;
                        *flags |= 0x40000;
                        *flags &= ~0x20000;
                        *flags &= ~0x10000;
                    } else if (file->common.valueC == 1) {
                        u32 *flags = &lbl_803381B4;
                        *flags &= ~0x40000;
                        *flags |= 0x20000;
                        *flags &= ~0x10000;
                    } else if (file->common.valueC == 2) {
                        u32 *flags = &lbl_803381B4;
                        *flags &= ~0x40000;
                        *flags &= ~0x20000;
                        *flags |= 0x10000;
                    }
                    lbl_80338100->valueC = 1;
                }
                lbl_80338100->slotState[lbl_80338100->chan] = 1;
                fn_80008264(4, 0);
            }
        } else {
            fn_800090C0(lbl_80338100->chan, result);
        }
        break;
    }
    return 0;
}
