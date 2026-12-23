/* The Dolphin SDK's OS library, OSReboot.c: reloads the apploader from the disc and runs it. */
#include "dolphin/os/OS.h"
#include "dolphin/dvd/dvd.h"
#include "dolphin/ai/ai.h"
#include "dolphin/os/OSReset.h"

typedef struct ApploaderHeader {
    /* 0x00 */ char date[16];
    /* 0x10 */ u32 entry;
    /* 0x14 */ u32 size;
    /* 0x18 */ u32 rebootSize;
    /* 0x1C */ u32 reserved2;
} ApploaderHeader;

static ApploaderHeader Header ATTRIBUTE_ALIGN(32);
static void* SaveStart;
static void* SaveEnd;
static volatile BOOL Prepared;

extern u32 UNK_817FFFF8 AT_ADDRESS(0x817FFFF8);
extern u32 UNK_817FFFFC AT_ADDRESS(0x817FFFFC);
extern u8 OS_REBOOT_BOOL AT_ADDRESS(0x800030E2);

static BOOL IsStreamEnabled(void) {
    if (DVDGetCurrentDiskID()->is_streaming) {
        return TRUE;
    }
    return FALSE;
}

static asm void Run(register void* entry) {
    // clang-format off
    nofralloc
    sync
    isync
    mtlr entry
    blr
    // clang-format on
}

static void Callback(s32 result, DVDCommandBlock* block) {
    Prepared = TRUE;
}

static void ReadApploader(DVDCommandBlock* dvdCmd, void* addr, u32 offset, u32 numBytes) {
    OSTime start;

    DVDReadAbsAsyncPrio(dvdCmd, addr, (s32)numBytes, (s32)offset + 0x2440, NULL, 0);
    start = OSGetTime();
    while (DVDGetCommandBlockStatus(dvdCmd)) {
        if (!DVDCheckDisk() || OSGetTime() - start > OSSecondsToTicks(1)) {
            __OSDoHotReset(UNK_817FFFFC);
        }
    }
}

void __OSReboot(u32 resetCode, u32 bootDol) {
    OSContext exceptionContext;
    DVDCommandBlock dvdCmd;
    DVDCommandBlock dvdCmd2;
    DVDCommandBlock dvdCmd3;
    u32 numBytes;
    u32 offset;
    OSTime start;

    OSDisableInterrupts();
    UNK_817FFFFC = 0;
    UNK_817FFFF8 = 0;
    OS_REBOOT_BOOL = TRUE;
    BOOT_REGION_START = (u32)SaveStart;
    BOOT_REGION_END = (u32)SaveEnd;
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);
    DVDInit();
    DVDSetAutoInvalidation(TRUE);
    DVDResume();
    Prepared = FALSE;
    __DVDPrepareResetAsync(Callback);
    __OSMaskInterrupts(0xFFFFFFE0);
    __OSUnmaskInterrupts(0x400);
    OSEnableInterrupts();
    start = OSGetTime();
    while (Prepared != TRUE) {
        if (!DVDCheckDisk() || OSGetTime() - start > OSSecondsToTicks(1)) {
            __OSDoHotReset(UNK_817FFFFC);
        }
    }
    if (!__OSIsGcam && IsStreamEnabled()) {
        AISetStreamVolLeft(0);
        AISetStreamVolRight(0);
        DVDCancelStreamAsync(&dvdCmd, NULL);
        start = OSGetTime();
        while (DVDGetCommandBlockStatus(&dvdCmd)) {
            if (!DVDCheckDisk() || OSGetTime() - start > OSSecondsToTicks(1)) {
                __OSDoHotReset(UNK_817FFFFC);
            }
        }
        AISetStreamPlayState(0);
    }
    ReadApploader(&dvdCmd2, &Header, 0, sizeof(Header));
    offset = Header.size + sizeof(Header);
    numBytes = OSRoundUp32B(Header.rebootSize);
    ReadApploader(&dvdCmd3, (void*)0x81300000, offset, numBytes);
    ICInvalidateRange((void*)0x81300000, numBytes);
    OSDisableInterrupts();
    ICFlashInvalidate();
    Run((void*)0x81300000);
}
