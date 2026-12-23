/* The Dolphin SDK's AX library, AXOut.c: the frame loop. The audio interface's DMA
   interrupt and the DSP's resume callback between them start each new frame. */
#include "dolphin/__ax.h"
#include "dolphin/ai/ai.h"
#include "dolphin/dsp.h"

static s16 __AXOutBuffer[2][320] ATTRIBUTE_ALIGN(32);
static s32 __AXOutSBuffer[160] ATTRIBUTE_ALIGN(32);
static DSPTaskInfo __AXDSPTask;
static u16 __AXDramImage[8192];
static AXPROFILE __AXLocalProfile;
static volatile u32 __AXOutFrame;
static volatile u32 __AXOutDspReady;
static volatile OSTime __AXOsTime;
static AXCallback __AXUserFrameCallback;
static volatile BOOL __AXDSPInitFlag;
static BOOL __AXDSPDoneFlag;
static volatile u32 __AXAiDmaFrame;
static OSThreadQueue __AXOutThreadQueue;

#define BUFFER_MEMSET(buffer, size)        \
    {                                      \
        u32* p = (u32*)(buffer);           \
        int i;                             \
        for (i = 0; i < (size) / 4; i++) { \
            *p = 0;                        \
            p++;                           \
        }                                  \
    }

void __AXOutNewFrame(u32 lessDspCycles) {
    u32 cl;
    AXPROFILE* profile;

    __AXLocalProfile.axFrameStart = OSGetTime();
    __AXSyncPBs(lessDspCycles);
    __AXPrintStudio();
    cl = __AXGetCommandListAddress();
    DSPSendMailToDSP(0xBABE0180);
    while (DSPCheckMailToDSP()) {
    }
    DSPSendMailToDSP(cl);
    while (DSPCheckMailToDSP()) {
    }
    __AXServiceCallbackStack();
    __AXLocalProfile.auxProcessingStart = OSGetTime();
    __AXProcessAux();
    __AXLocalProfile.auxProcessingEnd = OSGetTime();
    __AXLocalProfile.userCallbackStart = OSGetTime();
    if (__AXUserFrameCallback) {
        __AXUserFrameCallback();
    }
    __AXLocalProfile.userCallbackEnd = OSGetTime();
    __AXNextFrame(__AXOutSBuffer, &__AXOutBuffer[__AXOutFrame][0]);
    __AXOutFrame++;
    __AXOutFrame %= 2;
    AIInitDMA((u32)&__AXOutBuffer[__AXOutFrame][0], 0x280);
    __AXLocalProfile.axFrameEnd = OSGetTime();
    __AXLocalProfile.axNumVoices = __AXGetNumVoices();
    profile = __AXGetCurrentProfile();
    if (profile) {
        u8* src;
        u8* dest;
        int i;

        src = (u8*)&__AXLocalProfile;
        dest = (u8*)profile;
        for (i = 0; i < sizeof(AXPROFILE); i++) {
            *dest = *src;
            dest++;
            src++;
        }
    }
}

void __AXOutAiCallback(void) {
    if (__AXOutDspReady == 0) {
        __AXOsTime = OSGetTime();
    }
    if (__AXOutDspReady == 1) {
        __AXOutDspReady = 0;
        __AXOutNewFrame(0);
    } else {
        __AXOutDspReady = 2;
        DSPAssertTask(&__AXDSPTask);
    }
}

static void __AXDSPInitCallback(void* task) {
    __AXDSPInitFlag = TRUE;
}

static void __AXDSPResumeCallback(void* task) {
    if (__AXOutDspReady == 2) {
        __AXOutDspReady = 0;
        __AXOutNewFrame((u32)(OSGetTime() - __AXOsTime) / 4);
    } else {
        __AXOutDspReady = 1;
    }
}

static void __AXDSPDoneCallback(void* task) {
    __AXDSPDoneFlag = TRUE;
    OSWakeupThread(&__AXOutThreadQueue);
}

void __AXOutInitDSP(void) {
    __AXDSPTask.iram_mmem_addr = (u16*)axDspSlave;
    __AXDSPTask.iram_length = axDspSlaveLength;
    __AXDSPTask.iram_addr = 0;
    __AXDSPTask.dram_mmem_addr = __AXDramImage;
    __AXDSPTask.dram_length = 0x2000;
    __AXDSPTask.dram_addr = 0;
    __AXDSPTask.dsp_init_vector = 0x10;
    __AXDSPTask.dsp_resume_vector = 0x30;
    __AXDSPTask.init_cb = __AXDSPInitCallback;
    __AXDSPTask.res_cb = __AXDSPResumeCallback;
    __AXDSPTask.done_cb = __AXDSPDoneCallback;
    __AXDSPTask.req_cb = NULL;
    __AXDSPTask.priority = 0;
    __AXDSPInitFlag = FALSE;
    __AXDSPDoneFlag = FALSE;
    OSInitThreadQueue(&__AXOutThreadQueue);
    if (!DSPCheckInit()) {
        DSPInit();
    }
    DSPAddTask(&__AXDSPTask);
    while (!__AXDSPInitFlag) {
    }
}

void __AXOutInit(void) {
    __AXOutFrame = 0;
    __AXAiDmaFrame = 0;
    BUFFER_MEMSET(__AXOutBuffer, 0x500);
    DCFlushRange(__AXOutBuffer, 0x500);
    BUFFER_MEMSET(__AXOutSBuffer, 0x280);
    DCFlushRange(__AXOutSBuffer, 0x280);
    __AXOutInitDSP();
    AIRegisterDMACallback(__AXOutAiCallback);
    __AXNextFrame(__AXOutSBuffer, &__AXOutBuffer[1][0]);
    __AXOutDspReady = 1;
    __AXUserFrameCallback = NULL;
    AIInitDMA((u32)&__AXOutBuffer[__AXOutFrame][0], 0x280);
    AIStartDMA();
}

void AXRegisterCallback(AXCallback callback) {
    __AXUserFrameCallback = callback;
}
