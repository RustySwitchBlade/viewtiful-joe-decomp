/* The Dolphin SDK's AXFX library, delay.c: a three-channel delay line for an auxiliary bus.
   0x801D8AE0..0x801D8F8C. */
#include "dolphin/types.h"
#include "dolphin/os/OS.h"

typedef struct AXFX_BUFFERUPDATE {
    s32* left;
    s32* right;
    s32* surround;
} AXFX_BUFFERUPDATE;

typedef struct AXFX_DELAY {
    u32 currentSize[3];     /* 0x00, in frames of 160 samples */
    u32 currentPos[3];      /* 0x0C */
    u32 currentFeedback[3]; /* 0x18, in 1/128 */
    u32 currentOutput[3];   /* 0x24, in 1/128 */
    s32* left;              /* 0x30 */
    s32* right;             /* 0x34 */
    s32* sur;               /* 0x38 */
    u32 delay[3];           /* 0x3C, milliseconds */
    u32 feedback[3];        /* 0x48, percent */
    u32 output[3];          /* 0x54, percent */
} AXFX_DELAY;

extern void* (*__AXFXAlloc)(u32);
extern void (*__AXFXFree)(void*);

int AXFXDelaySettings(AXFX_DELAY* delay);
int AXFXDelayShutdown(AXFX_DELAY* delay);

void AXFXDelayCallback(AXFX_BUFFERUPDATE* bufferUpdate, AXFX_DELAY* delay) {
    s32 l, r, s;
    s32* lBuf;
    s32* rBuf;
    s32* sBuf;
    u32 i;
    s32* left;
    s32* right;
    s32* sur;

    lBuf = delay->left + delay->currentPos[0] * 160;
    rBuf = delay->right + delay->currentPos[1] * 160;
    sBuf = delay->sur + delay->currentPos[2] * 160;
    left = bufferUpdate->left;
    right = bufferUpdate->right;
    sur = bufferUpdate->surround;

    for (i = 0; i < 160; i++) {
        l = *lBuf;
        r = *rBuf;
        s = *sBuf;
        *lBuf++ = *left + ((s32)(l * delay->currentFeedback[0]) >> 7);
        *rBuf++ = *right + ((s32)(r * delay->currentFeedback[1]) >> 7);
        *sBuf++ = *sur + ((s32)(s * delay->currentFeedback[2]) >> 7);
        *left++ = (s32)(l * delay->currentOutput[0]) >> 7;
        *right++ = (s32)(r * delay->currentOutput[1]) >> 7;
        *sur++ = (s32)(s * delay->currentOutput[2]) >> 7;
    }

    delay->currentPos[0] = (delay->currentPos[0] + 1) % delay->currentSize[0];
    delay->currentPos[1] = (delay->currentPos[1] + 1) % delay->currentSize[1];
    delay->currentPos[2] = (delay->currentPos[2] + 1) % delay->currentSize[2];
}

int AXFXDelaySettings(AXFX_DELAY* delay) {
    u32 i;
    s32* l;
    s32* r;
    s32* s;
    BOOL old;

    AXFXDelayShutdown(delay);
    old = OSDisableInterrupts();

    for (i = 0; i < 3; i++) {
        delay->currentSize[i] = ((delay->delay[i] - 5) * 32 + 159) / 160;
        delay->currentPos[i] = 0;
        delay->currentFeedback[i] = (delay->feedback[i] << 7) / 100;
        delay->currentOutput[i] = (delay->output[i] << 7) / 100;
    }

    delay->left = __AXFXAlloc(delay->currentSize[0] * 160 * 4);
    delay->right = __AXFXAlloc(delay->currentSize[1] * 160 * 4);
    delay->sur = __AXFXAlloc(delay->currentSize[2] * 160 * 4);

    l = delay->left;
    r = delay->right;
    s = delay->sur;

    for (i = 0; i < delay->currentSize[0] * 160; i++) {
        *l++ = 0;
    }
    for (i = 0; i < delay->currentSize[1] * 160; i++) {
        *r++ = 0;
    }
    for (i = 0; i < delay->currentSize[2] * 160; i++) {
        *s++ = 0;
    }

    OSRestoreInterrupts(old);
    return 1;
}

int AXFXDelayInit(AXFX_DELAY* delay) {
    BOOL old = OSDisableInterrupts();

    delay->left = NULL;
    delay->right = NULL;
    delay->sur = NULL;
    OSRestoreInterrupts(old);
    return AXFXDelaySettings(delay);
}

int AXFXDelayShutdown(AXFX_DELAY* delay) {
    BOOL old = OSDisableInterrupts();

    if (delay->left) {
        __AXFXFree(delay->left);
    }
    if (delay->right) {
        __AXFXFree(delay->right);
    }
    if (delay->sur) {
        __AXFXFree(delay->sur);
    }
    OSRestoreInterrupts(old);
    return 1;
}
