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

typedef struct CardWork {
    s8 state0;
    s8 step;
    u8 pad2[0x6];
    s32 mode;
    u8 padC[0x8];
    s32 mountResult[2];
    s32 slotState[2];
    u8 pad24[0x10];
    s32 chan;
    s32 fileNo;
    s32 freeBytes;
    s32 freeFiles;
    CARDFileInfo file;
    void *buffer;
    void *workArea;
    void *stat;
} CardWork;

extern CardWork *lbl_80338100;
extern const char lbl_801F6E38[];

s32 CARDMountAsync(s32 chan, void *workArea, CARDCallback detach, CARDCallback attach);
s32 CARDGetResultCode(s32 chan);
s32 CARDCheck(s32 chan);
s32 CARDOpen(s32 chan, const char *name, CARDFileInfo *file);
s32 CARDWriteAsync(CARDFileInfo *file, void *buffer, s32 length, s32 offset, CARDCallback callback);
s32 CARDReadAsync(CARDFileInfo *file, void *buffer, s32 length, s32 offset, CARDCallback callback);
s32 CARDFreeBlocks(s32 chan, s32 *bytes, s32 *files);
s32 CARDCreateAsync(s32 chan, const char *name, u32 size, CARDFileInfo *file, CARDCallback callback);
s32 CARDSetStatusAsync(s32 chan, s32 fileNo, void *stat, CARDCallback callback);
s32 CARDGetStatus(s32 chan, s32 fileNo, void *stat);
void *memset();
s32 fn_80007FB8(s32 chan, s32 result);
void fn_80007FE8(void);
s32 fn_80008E1C(void);
s32 fn_80009050(void);
s32 fn_800090C0(s32 chan, s32 result);
s32 fn_800092BC(s32 chan, s32 arg);

/* Runs one step of the memory card sequence and returns 0 while it is still in progress. */
s32 fn_80007B0C(void)
{
    s32 result;

    fn_800092BC(lbl_80338100->chan, 0);
    switch (lbl_80338100->step) {
    case 0:
        result = lbl_80338100->mountResult[lbl_80338100->chan];
        if (result == 0) {
            CARDMountAsync(lbl_80338100->chan, lbl_80338100->workArea, 0, 0);
            lbl_80338100->step++;
            break;
        }
        return fn_80007FB8(lbl_80338100->chan, result);
    case 1:
        result = CARDGetResultCode(lbl_80338100->chan);
        if (result != -6 && result != 0) {
            return fn_80007FB8(lbl_80338100->chan, result);
        }
        lbl_80338100->slotState[0] = -1;
        CARDCheck(lbl_80338100->chan);
        lbl_80338100->step++;
        break;
    case 2:
        result = CARDGetResultCode(lbl_80338100->chan);
        if (result == 0) {
            lbl_80338100->step++;
            break;
        }
        return fn_80007FB8(lbl_80338100->chan, result);
    case 3:
        result = CARDOpen(lbl_80338100->chan, lbl_801F6E38, &lbl_80338100->file);
        switch (result) {
        case -4:
            if (lbl_80338100->mode == 3) {
                lbl_80338100->freeBytes = lbl_80338100->freeFiles = 0;
                lbl_80338100->step++;
                break;
            }
            return 2;
        case 0:
            lbl_80338100->fileNo = lbl_80338100->file.fileNo;
            if (lbl_80338100->mode == 3) {
                u32 *flags = &lbl_803381B4;
                *flags |= 0x20000000;
                CARDWriteAsync(&lbl_80338100->file, lbl_80338100->buffer, 0x8000, 0, 0);
                lbl_80338100->step = 8;
            } else {
                CARDReadAsync(&lbl_80338100->file, lbl_80338100->buffer, 0x8000, 0, 0);
                lbl_80338100->step = 9;
            }
            break;
        default:
            return fn_80007FB8(lbl_80338100->chan, result);
        }
        break;
    case 4:
        result = CARDFreeBlocks(lbl_80338100->chan, &lbl_80338100->freeBytes, &lbl_80338100->freeFiles);
        switch (result) {
        case 0: {
            u32 *flags = &lbl_803381B4;
            *flags &= ~0x20000000;
            if (lbl_80338100->freeBytes < 0x8000 || lbl_80338100->freeFiles <= 0) {
                return -9;
            }
            lbl_80338100->slotState[lbl_80338100->chan] = 2;
            *flags |= 0x20000000;
            CARDCreateAsync(lbl_80338100->chan, lbl_801F6E38, 0x8000, &lbl_80338100->file, 0);
            lbl_80338100->step++;
            break;
        }
        default: {
            u32 *flags = &lbl_803381B4;
            *flags &= ~0x20000000;
        }
        /* fall through */
        case -1:
            return fn_80007FB8(lbl_80338100->chan, result);
        }
        break;
    case 5:
        result = CARDGetResultCode(lbl_80338100->chan);
        switch (result) {
        case 0: {
            u32 *flags = &lbl_803381B4;
            *flags |= 0x20000000;
            CARDWriteAsync(&lbl_80338100->file, lbl_80338100->buffer, 0x8000, 0, 0);
            lbl_80338100->step++;
            break;
        }
        default: {
            u32 *flags = &lbl_803381B4;
            *flags &= ~0x20000000;
        }
        /* fall through */
        case -1:
            return fn_80007FB8(lbl_80338100->chan, result);
        }
        break;
    case 6:
        result = CARDGetResultCode(lbl_80338100->chan);
        switch (result) {
        case 0: {
            u32 *flags = &lbl_803381B4;
            *flags &= ~0x20000000;
            lbl_80338100->fileNo = lbl_80338100->file.fileNo;
            memset(lbl_80338100->stat, 0, 0x6C);
            fn_80007FE8();
            CARDSetStatusAsync(lbl_80338100->chan, lbl_80338100->fileNo, lbl_80338100->stat, 0);
            lbl_80338100->step++;
            break;
        }
        default: {
            u32 *flags = &lbl_803381B4;
            *flags &= ~0x20000000;
        }
        /* fall through */
        case -1:
            return fn_80007FB8(lbl_80338100->chan, result);
        }
        break;
    case 7: {
        u32 *flags = &lbl_803381B4;
        *flags &= ~0x20000000;
        result = CARDGetResultCode(lbl_80338100->chan);
        if (result != 0) {
            return fn_80007FB8(lbl_80338100->chan, result);
        }
        lbl_80338100->slotState[lbl_80338100->chan] = 1;
        return 1;
    }
    case 8:
        result = CARDGetResultCode(lbl_80338100->chan);
        switch (result) {
        case 0: {
            u32 *flags = &lbl_803381B4;
            *flags &= ~0x20000000;
            return 1;
        }
        default: {
            u32 *flags = &lbl_803381B4;
            *flags &= ~0x20000000;
        }
        /* fall through */
        case -1:
            return fn_80007FB8(lbl_80338100->chan, result);
        }
    case 9:
        result = CARDGetStatus(lbl_80338100->chan, lbl_80338100->fileNo, lbl_80338100->stat);
        if (result == 0) {
            if (!fn_80009050()) {
                return -0x32;
            }
            CARDReadAsync(&lbl_80338100->file, lbl_80338100->buffer, 0x8000, 0, 0);
            lbl_80338100->slotState[lbl_80338100->chan] = 1;
            lbl_80338100->step++;
        } else {
            fn_800090C0(lbl_80338100->chan, result);
        }
        /* fall through */
    case 10:
        result = CARDGetResultCode(lbl_80338100->chan);
        if (result == 0) {
            if (!fn_80008E1C()) {
                return -0x32;
            }
            return 1;
        }
        return fn_80007FB8(lbl_80338100->chan, result);
    }
    return 0;
}
