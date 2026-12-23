#include "game.h"

typedef s64 OSTime;

typedef struct {
    s32 seconds;
    s32 minutes;
    s32 hours;
    s32 day;
    s32 month;
    s32 year;
    s32 weekDay;
    s32 yearDay;
    s32 milliseconds;
    s32 microseconds;
} CalendarTime;

typedef struct Block40 {
    u32 words[16];
} Block40;

typedef struct Block18 {
    u8 pad0[0xE];
    u8 valueE;
    u8 valueF;
    u8 pad10[4];
    s8 state14;
    u8 pad15[3];
} Block18;

/* One save slot, 0x400 bytes. */
typedef struct SaveSlot {
    OSTime time;
    u32 sum;
    u8 valueC;
    u8 number;
    u8 valueE;
    u8 valueF;
    u32 flags10;
    u32 value14;
    u8 data18[0x24];
    Block40 options;
    Block18 block7C;
    u8 data94[0x400 - 0x94];
} SaveSlot;

/* The block shared by all slots, 0x400 bytes. */
typedef struct SaveCommon {
    u32 sum;
    u8 pad4[4];
    u32 flags8;
    u8 valueC;
    u8 valueD;
    u8 padE[0x400 - 0xE];
} SaveCommon;

/* The part of the texture data that is copied. */
typedef struct SaveTexture {
    u32 words[0x800];
} SaveTexture;

/* The 0x8000-byte save image; the common block and the slots are stored twice. */
typedef struct SaveFile {
    char title[0x20];
    char date[0x20];
    SaveTexture texture;
    u8 pad2040[0x2400 - 0x2040];
    SaveCommon common;
    SaveSlot slots[10];
    SaveCommon commonCopy;
    SaveSlot slotCopies[10];
    u8 pad7C00[0x400];
} SaveFile;

typedef struct CardMenu {
    u8 pad0[0x58];
    SaveFile *buffer;
} CardMenu;

typedef struct SaveWork {
    u8 pad0[0xD4];
    union {
        u32 word;
        struct {
            u16 high;
            u16 low;
        } half;
    } valueD4;
    u8 padD8[4];
    u32 valueDC;
    u8 dataE0[0x24];
    Block40 options;
    u8 pad144[8];
    Block18 block14C;
    u8 pad164[0x730 - 0x164];
    u8 data730[0x318];
} SaveWork;

#define WORK ((SaveWork *)lbl_803381B0)

extern CardMenu *lbl_80338100;
extern SaveTexture lbl_802D0C60; /* the texture of the save image at lbl_802D0C20 */

void *memset(void *, int, unsigned int);
/* Matching aid: declared so that it returns a pointer but isn't taken for the compiler's builtin, which
   would copy inline. The original calls it without a full prototype. */
void *memcpy(void *, ...);
int sprintf(char *, const char *, ...);
OSTime OSGetTime(void);
void OSTicksToCalendarTime(OSTime ticks, CalendarTime *ct);
OSTime OSCalendarTimeToTicks(CalendarTime *ct);
void DCFlushRange(void *, u32);
u32 fn_80009080(void *, u32);

/* Writes slot `index` and the common block of the save image from the current game: the time, the game's
   fields, their checksums, a second copy of both blocks, and the header (title, date and texture). Then
   flushes the image from the data cache. */
void fn_80119B94(s32 index)
{
    CalendarTime ct;
    SaveFile *file = lbl_80338100->buffer;
    SaveSlot *slot;
    SaveCommon *common;
    u32 *flags;
    u8 slotC;
    s32 commonC;

    OSTicksToCalendarTime(OSGetTime(), &ct);
    slot = &file->slots[index];
    memset(slot, 0, 0x3B0);
    slot->number = index;
    switch (WORK->block14C.state14) {
    case 5:
    default:
        slotC = 0;
        break;
    case 6:
        slotC = 1;
        break;
    case 7:
        slotC = 2;
        break;
    case 8:
        slotC = 3;
        break;
    }
    slot->valueC = slotC;
    slot->time = OSCalendarTimeToTicks(&ct);
    slot->flags10 = WORK->valueD4.word & 0xFFFF0000;
    slot->value14 = WORK->valueDC;
    memcpy(slot->data18, WORK->dataE0, 0x24);
    memcpy(&slot->block7C, &WORK->block14C, 0x18);
    memcpy(slot->data94, WORK->data730, 0x318);
    slot->options = WORK->options;
    slot->valueE = WORK->block14C.valueE;
    slot->valueF = WORK->block14C.valueF;
    slot->sum = 0;
    slot->sum = fn_80009080(slot, 0x400);
    /* written with `+`: indexing swaps the operands of the add */
    *(file->slotCopies + index) = *slot;

    common = &file->common;
    common->flags8 |= WORK->valueD4.half.low;
    flags = &lbl_803381B4;
    common->valueD = !(*flags & 0x04000000);
    if (!(*flags & 0x40000)) {
        if (*flags & 0x20000) {
            commonC = 1;
        } else {
            commonC = 2;
        }
    } else {
        commonC = 0;
    }
    common->valueC = commonC;
    common->sum = 0;
    common->sum = fn_80009080(common, 0x400);
    file->commonCopy = *common;

    sprintf(file->title, "VIEWTIFUL JOE");
    sprintf(file->date, "%d/%d/%04d %02d:%02d:%02d", ct.month + 1, ct.day, ct.year, ct.hours, ct.minutes,
            ct.seconds);
    file->texture = lbl_802D0C60;
    DCFlushRange(file, 0x8000);
}

/* Writes only the header of the save image (title, date and texture) and flushes the image from the
   data cache. */
void fn_80119F50(void)
{
    CalendarTime ct;
    SaveFile *file = lbl_80338100->buffer;

    OSTicksToCalendarTime(OSGetTime(), &ct);
    sprintf(file->title, "VIEWTIFUL JOE");
    sprintf(file->date, "%d/%d/%04d %02d:%02d:%02d", ct.month + 1, ct.day, ct.year, ct.hours, ct.minutes,
            ct.seconds);
    file->texture = lbl_802D0C60;
    DCFlushRange(file, 0x8000);
}
