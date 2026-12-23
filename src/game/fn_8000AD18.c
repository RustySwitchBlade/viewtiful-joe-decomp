#include "game.h"

/* Laid out like the SDK's DVDFileInfo. */
typedef struct {
    u8 commandBlock[0x2C];
    void *userData;
    u32 startAddr;
    u32 length;
    void *callback;
} FileInfo;

/* Laid out like the SDK's ARQRequest. */
typedef struct ARQRequest {
    struct ARQRequest *next;
    u32 owner;
    u32 type;
    u32 priority;
    u32 source;
    u32 dest;
    u32 length;
    void (*callback)(struct ARQRequest *);
} ARQRequest;

typedef struct StreamFile {
    volatile u32 flags;     /* 0x00 */
    s32 entry;              /* 0x04 */
    FileInfo info;          /* 0x08 */
    struct StreamFile *prev; /* 0x44 */
    struct StreamFile *next; /* 0x48 */
    u32 value4C;            /* 0x4C */
    u32 value50;            /* 0x50 */
    u32 length;             /* 0x54 */
    s32 remaining;          /* 0x58 */
    s32 readSize;           /* 0x5C */
    u32 offset;             /* 0x60 */
    u32 dest;               /* 0x64 */
    u32 value68;            /* 0x68 */
    ARQRequest request;     /* 0x6C */
    u16 value8C;            /* 0x8C */
    u8 slot;                /* 0x8E */
    u8 part;                /* 0x8F */
    u8 done;                /* 0x90 */
} StreamFile;

typedef struct {
    s8 stage;               /* 0x00 */
    s8 step;                /* 0x01 */
    u8 pad02[0x06];
    u32 value8;             /* 0x08 */
    u8 pad0C[0x04];
    StreamFile *current;    /* 0x10 */
    StreamFile *queue;      /* 0x14 */
} StreamState;

typedef struct {
    u32 kind;
    u32 size;
    u32 dest;
    u32 offset;
} StreamPart;

typedef struct {
    u32 status;
    u32 value4;
    u32 value8;
    u32 valueC;
} StreamSlot;

typedef struct {
    u8 pad000[0xA98];
    s32 valueA98;
    s32 valueA9C;
    s32 valueAA0;
} GameFilter;

typedef void (*StreamPartHandler)(void *source, void *dest, u32 size);
typedef void (*StreamStage)(StreamState *state, StreamFile *file);

#define READ_BUFFER 0x805C8000
#define READ_BUFFER_SIZE 0x80000

extern StreamState lbl_80261D80;
extern volatile StreamPart lbl_80263044[];
extern volatile u32 lbl_802630A0[]; /* the first 0x20 bytes of the file */
extern volatile StreamSlot lbl_802630C0[];
extern StreamPartHandler lbl_8020E700[];
extern StreamStage lbl_8020E708[];

/* Matching aid: declared without a full prototype, because the original's call sets cr1 (crclr) as an unprototyped
   call does. */
void *memcpy(void *, ...);
int printf(const char *format, ...);
s32 DVDConvertPathToEntrynum(const char *path);
s32 DVDFastOpen(s32 entry, FileInfo *info);
void DVDClose(FileInfo *info);
s32 DVDReadAsyncPrio(FileInfo *info, void *addr, s32 length, s32 offset, void (*callback)(s32, FileInfo *), s32 prio);
void DCInvalidateRange(void *addr, u32 length);
void DCFlushRange(void *addr, u32 length);
void ARQPostRequest(ARQRequest *request, u32 owner, u32 type, u32 priority, u32 source, u32 dest, u32 length,
                    void (*callback)(ARQRequest *));
void fn_800E3330(s32);
void fn_800E33D0(void);
s32 fn_8000B5AC(StreamFile *file);
StreamFile *fn_8000B780(StreamState *state);

/* Copies a block that was read to its destination in main memory. */
void fn_8000AD18(void *source, void *dest, u32 size) {
    StreamFile *file = lbl_80261D80.current;

    memcpy(dest, source, size);
    lbl_802630C0[file->slot].value4 += size;
    DCFlushRange(dest, size);
}

/* ARAM transfer callback: clears the busy flag and counts the bytes. */
void fn_8000AD88(ARQRequest *request) {
    StreamFile *file = lbl_80261D80.current;

    file->flags &= ~0x40000000;
    lbl_802630C0[file->slot].value8 += request->length;
}

/* Starts the transfer of a block that was read to its destination in ARAM. */
void fn_8000ADC4(void *source, void *dest, u32 size) {
    StreamFile *file = lbl_80261D80.current;

    size = (size + 0x1F) & ~0x1F;
    DCFlushRange(source, size);
    file->flags |= 0x40000000;
    ARQPostRequest(&file->request, 0, 0, 1, (u32)source, (u32)dest, size, fn_8000AD88);
}

/* DVD read callback: clears the busy flag and records how the read ended. */
void fn_8000AE3C(s32 result, FileInfo *info) {
    StreamFile *file = info->userData;

    file->flags &= ~0x20000000;
    switch (result) {
    case -3:
        file->flags |= 0x10000000;
        break;
    case -2:
    case -1:
        file->flags |= 0x08000000;
        break;
    default:
        if (result != file->readSize) {
            file->flags |= 0x08000000;
        }
        break;
    }
}

/* Opens a file, reads its 0x20-byte header when flag 0x80000000 is set, and
   fills the list of parts at lbl_80263044, which ends with kind -1. */
void fn_8000AE90(StreamState *state, StreamFile *file) {
    u8 n;

    switch (state->step) {
    case 0:
        DVDFastOpen(file->entry, &file->info);
        if (file->length == 0) {
            file->length = file->info.length;
        }
        file->info.userData = file;
        state->step++;
        /* fallthrough */
    case 1:
        if (file->flags & 0x80000000) {
            file->readSize = 0x20;
            file->flags |= 0x20000000;
            DVDReadAsyncPrio(&file->info, (void *)lbl_802630A0, 0x20, 0, fn_8000AE3C, 2);
            state->step++;
            state->value8 = file->value4C;
        } else {
            lbl_80263044[0].kind = file->value68;
            lbl_80263044[0].size = file->length;
            lbl_80263044[0].dest = file->value4C;
            lbl_802630C0[file->slot].valueC = lbl_80263044[0].dest;
            lbl_80263044[0].offset = 0;
            lbl_80263044[1].kind = -1;
            state->step = 0;
            state->stage++;
            file->part = 0;
        }
        lbl_802630C0[file->slot].status = 2;
        break;
    case 2:
        if (file->flags & 0x20000000) {
            break;
        }
        if (file->flags & 0x10000000) {
            state->stage = 2;
            state->step = 0;
            break;
        }
        if (file->flags & 0x08000000) {
            state->step = 0;
            file->flags &= ~0x08000000;
            break;
        }
        n = 0;
        DCInvalidateRange((void *)lbl_802630A0, 0x20);
        if (lbl_802630A0[3] != 0) {
            lbl_80263044[n].kind = 0;
            lbl_80263044[n].size = lbl_802630A0[2];
            lbl_80263044[n].dest = file->value4C;
            lbl_80263044[n].offset = 0x20;
            lbl_802630C0[file->slot].valueC = lbl_80263044[n].dest;
            n++;
        }
        if (lbl_802630A0[5] != 0) {
            lbl_80263044[n].kind = 1;
            lbl_80263044[n].size = lbl_802630A0[4];
            lbl_80263044[n].dest = file->value50;
            lbl_80263044[n].offset = lbl_802630A0[2] + 0x20;
            n++;
        }
        lbl_80263044[n].kind = -1;
        state->step = 0;
        state->stage++;
        file->part = 0;
        break;
    }
}

/* Reads the parts listed at lbl_80263044 in blocks of up to 0x80000 bytes and
   passes each block to the part's handler in lbl_8020E700. */
void fn_8000B110(StreamState *state, StreamFile *file) {
    u8 n = file->part;
    s32 size;

    switch (state->step) {
    case 0:
        switch (lbl_80263044[n].kind) {
        case -1:
            file->flags |= 0x04000000;
            state->step = 0;
            state->stage++;
            break;
        case 0:
        case 1:
            file->remaining = lbl_80263044[n].size;
            file->dest = lbl_80263044[n].dest;
            file->offset = lbl_80263044[n].offset;
            state->step++;
            break;
        }
        break;
    case 1:
        size = file->remaining;
        if (size > READ_BUFFER_SIZE) {
            size = READ_BUFFER_SIZE;
        }
        size = (size + 0x1F) & ~0x1F;
        file->readSize = size;
        file->flags |= 0x20000000;
        DVDReadAsyncPrio(&file->info, (void *)READ_BUFFER, size, file->offset, fn_8000AE3C, 2);
        state->step++;
        break;
    case 2:
        if (file->flags & 0x20000000) {
            break;
        }
        if (file->flags & 0x10000000) {
            state->step = 0;
            state->stage++;
            break;
        }
        if (file->flags & 0x08000000) {
            state->step = 1;
            file->flags &= ~0x08000000;
            break;
        }
        lbl_8020E700[lbl_80263044[n].kind]((void *)READ_BUFFER, (void *)file->dest, file->readSize);
        state->step++;
        break;
    case 3:
        if (file->flags & 0x40000000) {
            break;
        }
        file->remaining -= file->readSize;
        file->offset += file->readSize;
        file->dest += file->readSize;
        if (file->remaining <= 0) {
            if (lbl_80263044[n].dest == 0) {
                state->value8 += (lbl_80263044[n].size + 0x1F) & ~0x1F;
            }
            file->part++;
            state->step = 0;
        } else {
            state->step = 1;
        }
        break;
    }
}

/* Closes the file and sets its slot's status: 0x80 if it was read, 0x40 if the read was cancelled (DVD result -3). */
void fn_8000B350(StreamState *state, StreamFile *file) {
    DVDClose(&file->info);
    if (file->flags & 0x04000000) {
        lbl_802630C0[file->slot].status = 0x80;
    } else if (file->flags & 0x10000000) {
        lbl_802630C0[file->slot].status = 0x40;
    }
    file->done = 1;
}

/* Runs the current file through the stages in lbl_8020E708 until it is done. */
void fn_8000B3CC(void) {
    StreamState *state = &lbl_80261D80;
    StreamFile *file;

    state->stage = 0;
    state->step = 0;
    file = state->current;
    while (file->done == 0) {
        lbl_8020E708[state->stage](state, file);
        fn_800E3330(1);
    }
    file->flags = 0;
    state->current = 0;
    fn_800E33D0();
}

/* Looks up a path; if length is not NULL and the file exists, also gets the
   file's length. */
s32 fn_8000B460(const char *path, s32 *length) {
    FileInfo info;
    s32 entry = DVDConvertPathToEntrynum(path);

    if (length != 0 && entry != -1) {
        DVDFastOpen(entry, &info);
        *length = info.length;
        DVDClose(&info);
    }
    return entry;
}

/* Queues a file to be read; returns its slot, -1 if the file does not exist or
   -2 if all 32 file records are in use. */
s32 fn_8000B4BC(const char *path, void *buffer, s32 value50, s32 length, u32 value8C, u32 value68, s32 unused) {
    StreamState *state = &lbl_80261D80;
    s32 hasHeader = 0;
    s32 entry;
    StreamFile *file;

    if (((GameFilter *)lbl_803381B0)->valueA9C != 0) {
        printf("@@@@@@@@@@@@@@@ Filter Move!!! @@@@@@@@@@\n");
        ((GameFilter *)lbl_803381B0)->valueA98 = 0;
        ((GameFilter *)lbl_803381B0)->valueA9C = 0;
        ((GameFilter *)lbl_803381B0)->valueAA0 = 0;
    }
    if (value68 & 0x100) {
        hasHeader = 1;
        value68 &= ~0x100;
    }
    entry = DVDConvertPathToEntrynum(path);
    if (entry == -1) {
        return -1;
    }
    file = fn_8000B780(state);
    if (file == 0) {
        return -2;
    }
    file->entry = entry;
    file->value4C = (u32)buffer;
    file->value50 = value50;
    file->offset = 0;
    file->length = length;
    file->value8C = value8C;
    file->value68 = value68;
    if (hasHeader) {
        file->flags |= 0x80000000;
    }
    return fn_8000B5AC(file);
}
