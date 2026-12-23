/* What the AX library's files share with each other. */
#ifndef DOLPHIN_AX_INTERNAL_H
#define DOLPHIN_AX_INTERNAL_H

#include "dolphin/ax.h"
#include "dolphin/os/OS.h"

AXVPB* __AXGetStackHead(u32 priority);
void __AXServiceCallbackStack(void);
void __AXInitVoiceStacks(void);
void __AXPushFreeStack(AXVPB* p);
void __AXPushCallbackStack(AXVPB* p);
AXVPB* __AXPopCallbackStack(void);
void __AXRemoveFromStack(AXVPB* p);

void __AXAuxInit(void);
void __AXGetAuxAInput(u32* p);
void __AXGetAuxAInputDpl2(u32* p);
void __AXGetAuxAOutput(u32* p);
void __AXGetAuxAOutputDpl2R(u32* p);
void __AXGetAuxAOutputDpl2Ls(u32* p);
void __AXGetAuxAOutputDpl2Rs(u32* p);
void __AXGetAuxBInput(u32* p);
void __AXGetAuxBOutput(u32* p);
void __AXGetAuxBForDPL2(u32* p);
void __AXGetAuxBOutputDPL2(u32* p);
void __AXProcessAux(void);

u32 __AXGetCommandListCycles(void);
u32 __AXGetCommandListAddress(void);
void __AXNextFrame(void* sbuffer, void* buffer);
extern u16 __AXCompressorTable[];
u32 __AXGetStudio(void);
u32 __AXGetPBs(void);
void __AXClInit(void);
void __AXOutInit(void);
void __AXSPBInit(void);
void __AXDepopVoice(AXPB* p);
void __AXPrintStudio(void);
void __AXSyncPBs(u32 lessDspCycles);
u32 __AXGetNumVoices(void);
AXPROFILE* __AXGetCurrentProfile(void);
extern u8 axDspSlave[AX_DSP_SLAVE_LENGTH * sizeof(u16)];
extern u16 axDspSlaveLength;
void __AXVPBInit(void);
extern u32 __AXClMode;

void __AXSetPBDefault(AXVPB* p);

#endif
