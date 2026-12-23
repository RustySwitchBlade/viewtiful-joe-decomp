/* The Dolphin SDK's EXI library, EXIUart.c: debug text out through a development console's
   serial port or a Barnacle adapter. */
#include "dolphin/exi/EXIBios.h"
#include "dolphin/os/OS.h"

#define EXI_MAGIC 0xA5FF005A

static s32 Chan;
static u32 Dev;
static u32 Enabled = 0;
static u32 BarnacleEnabled = 0;

static BOOL ProbeBarnacle(s32 chan, u32 dev, u32* revision) {
    BOOL err;
    u32 cmd;

    if (chan != 2 && dev == 0 && !EXIAttach(chan, NULL)) {
        return FALSE;
    }
    err = !EXILock(chan, dev, NULL);
    if (!err) {
        err = !EXISelect(chan, dev, 0);
        if (!err) {
            cmd = 0x20011300;
            err = FALSE;
            err |= !EXIImm(chan, &cmd, 4, EXI_WRITE, NULL);
            err |= !EXISync(chan);
            err |= !EXIImm(chan, revision, 4, EXI_READ, NULL);
            err |= !EXISync(chan);
            err |= !EXIDeselect(chan);
        }
        EXIUnlock(chan);
    }
    if (chan != 2 && dev == 0) {
        EXIDetach(chan);
    }
    if (err) {
        return FALSE;
    }
    return (*revision != 0xFFFFFFFF) ? TRUE : FALSE;
}

void __OSEnableBarnacle(s32 chan, u32 dev) {
    u32 id;

    if (EXIGetID(chan, dev, &id)) {
        switch (id) {
        case 0xFFFFFFFF:
        case 0x80000004:
        case 0x80000008:
        case 0x80000010:
        case 0x80000020:
        case 0x01010000:
        case 0x01020000:
        case 0x02020000:
        case 0x03010000:
        case 0x04020100:
        case 0x04020200:
        case 0x04020300:
        case 0x04040404:
        case 0x04060000:
        case 0x04120000:
        case 0x04130000:
        case 0x04220000:
        case 0x00000004:
        case 0x00000008:
        case 0x00000010:
        case 0x00000020:
            break;
        default:
            if (ProbeBarnacle(chan, dev, &id)) {
                Chan = chan;
                Dev = dev;
                Enabled = BarnacleEnabled = EXI_MAGIC;
            }
            break;
        }
    }
}

u32 InitializeUART(u32 baudRate) {
    if (BarnacleEnabled == EXI_MAGIC) {
        return 0;
    }
    if (!(OSGetConsoleType() & 0x10000000)) {
        Enabled = 0;
        return 2;
    } else {
        Chan = 0;
        Dev = 1;
        Enabled = EXI_MAGIC;
        return 0;
    }
}

static int QueueLength(void) {
    u32 cmd;

    if (!EXISelect(Chan, Dev, 3)) {
        return -1;
    }
    cmd = 0x20010000;
    EXIImm(Chan, &cmd, 4, EXI_WRITE, NULL);
    EXISync(Chan);
    EXIImm(Chan, &cmd, 1, EXI_READ, NULL);
    EXISync(Chan);
    EXIDeselect(Chan);
    return 16 - (int)((cmd >> 24) & 0xFF);
}

u32 WriteUARTN(const void* buf, unsigned long len) {
    BOOL enabled;
    u32 cmd;
    int qLen;
    long xLen;
    char* ptr;
    u32 error;

    if (Enabled != EXI_MAGIC) {
        return 2;
    }
    enabled = OSDisableInterrupts();
    if (!EXILock(Chan, Dev, NULL)) {
        OSRestoreInterrupts(enabled);
        return 0;
    }
    for (ptr = (char*)buf; ptr - (char*)buf < len; ptr++) {
        if (*ptr == '\n') {
            *ptr = '\r';
        }
    }
    error = 0;
    cmd = 0xA0010000;
    while (len) {
        qLen = QueueLength();
        if (qLen < 0) {
            error = 3;
            break;
        }
        if (qLen < 12 && qLen < len) {
            continue;
        }
        if (!EXISelect(Chan, Dev, 3)) {
            error = 3;
            break;
        }
        EXIImm(Chan, &cmd, 4, EXI_WRITE, NULL);
        EXISync(Chan);
        while (qLen && len) {
            if (qLen < 4 && qLen < len) {
                break;
            }
            xLen = (len < 4) ? (long)len : 4;
            EXIImm(Chan, (void*)buf, xLen, EXI_WRITE, NULL);
            (u8*)buf += xLen;
            len -= xLen;
            qLen -= xLen;
            EXISync(Chan);
        }
        EXIDeselect(Chan);
    }
    EXIUnlock(Chan);
    OSRestoreInterrupts(enabled);
    return error;
}
