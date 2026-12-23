/* The Dolphin SDK's AX library, AXVPB.c: the voices. The game edits its own copy of each
   voice's parameter block and marks what it changed; once a frame the marked parts are
   copied to the block the DSP reads, and the DSP's running state is copied back. */
#include "dolphin/__ax.h"

#define AX_SYNC_USER_SRCSELECT 0x00000001
#define AX_SYNC_USER_MIXCTRL 0x00000002
#define AX_SYNC_USER_STATE 0x00000004
#define AX_SYNC_USER_TYPE 0x00000008
#define AX_SYNC_USER_MIX 0x00000010
#define AX_SYNC_USER_ITD 0x00000020
#define AX_SYNC_USER_ITDTARGET 0x00000040
#define AX_SYNC_USER_UPDATE 0x00000080
#define AX_SYNC_USER_DPOP 0x00000100
#define AX_SYNC_USER_VE 0x00000200
#define AX_SYNC_USER_VEDELTA 0x00000400
#define AX_SYNC_USER_FIR 0x00000800
#define AX_SYNC_USER_ADDR 0x00001000
#define AX_SYNC_USER_LOOP 0x00002000
#define AX_SYNC_USER_LOOPADDR 0x00004000
#define AX_SYNC_USER_ENDADDR 0x00008000
#define AX_SYNC_USER_CURRADDR 0x00010000
#define AX_SYNC_USER_ADPCM 0x00020000
#define AX_SYNC_USER_SRC 0x00040000
#define AX_SYNC_USER_SRCRATIO 0x00080000
#define AX_SYNC_USER_ADPCMLOOP 0x00100000
#define AX_SYNC_USER_ALLPARAMS 0x80000000

static u32 __AXSrcCycles[5] = {3576, 3960, 5304, 6648, 6648};
static u32 __AXMainMixCycles[16] = {0, 760, 760, 1470, 760, 1520, 1520, 2230, 0, 1265, 1265, 2470, 1265, 2530, 2530, 3735};
static u32 __AXAuxMixCycles[32] = {0, 760, 760, 1470, 0, 1265, 1265, 2470, 760, 1520, 1520, 2230, 760, 2025, 2025, 3230, 0, 760, 760, 1470, 0, 1265, 1265, 2470, 1265, 2025, 2025, 2735, 1265, 2530, 2530, 3735};

static AXPB __AXPB[AX_MAX_VOICES] ATTRIBUTE_ALIGN(32);
static AXPBITDBUFFER __AXITD[AX_MAX_VOICES] ATTRIBUTE_ALIGN(32);
static u16 __AXUpdates[AX_MAX_VOICES][128] ATTRIBUTE_ALIGN(32);
static AXVPB __AXVPB[AX_MAX_VOICES];
static u32 __AXMaxDspCycles;
static u32 __AXRecDspCycles;
static u32 __AXNumVoices;

#define BUFFER_MEMSET(buffer, size)        \
    {                                      \
        u32* p = (u32*)(buffer);           \
        int i;                             \
        for (i = 0; i < (size) / 4; i++) { \
            *p = 0;                        \
            p++;                           \
        }                                  \
    }

u32 __AXGetNumVoices(void) {
    return __AXNumVoices;
}

void __AXServiceVPB(AXVPB* pvpb) {
    AXPB* ppbDsp;
    AXPB* ppbUser;
    u32 sync;
    u32* p32;
    u32* p32_2;
    u16* p16;
    u16* p16_2;
    u32 i;

    __AXNumVoices++;
    ppbDsp = &__AXPB[pvpb->index];
    ppbUser = &pvpb->pb;
    sync = pvpb->sync;
    if (sync == 0) {
        ppbUser->state = ppbDsp->state;
        ppbUser->ve.currentVolume = ppbDsp->ve.currentVolume;
        ppbUser->addr.currentAddressHi = ppbDsp->addr.currentAddressHi;
        ppbUser->addr.currentAddressLo = ppbDsp->addr.currentAddressLo;
        return;
    }
    if (sync & AX_SYNC_USER_ALLPARAMS) {
        p32 = (u32*)ppbDsp;
        p32_2 = (u32*)ppbUser;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        if (pvpb->updateCounter) {
            p32 = (u32*)&__AXUpdates[pvpb->index];
            p32_2 = (u32*)&pvpb->updateData;
            for (i = pvpb->updateCounter; i; i--) {
                *p32_2 = *p32;
                p32_2++;
                p32++;
            }
        }
        return;
    }
    if (sync & AX_SYNC_USER_SRCSELECT) {
        ppbDsp->srcSelect = ppbUser->srcSelect;
        ppbDsp->coefSelect = ppbUser->coefSelect;
    }
    if (sync & AX_SYNC_USER_MIXCTRL) {
        ppbDsp->mixerCtrl = ppbUser->mixerCtrl;
    }
    if (sync & AX_SYNC_USER_STATE) {
        ppbDsp->state = ppbUser->state;
    } else {
        ppbUser->state = ppbDsp->state;
    }
    if (sync & AX_SYNC_USER_TYPE) {
        ppbDsp->type = ppbUser->type;
    }
    if (sync & AX_SYNC_USER_MIX) {
        ppbDsp->mix.vL = ppbUser->mix.vL;
        ppbDsp->mix.vDeltaL = ppbUser->mix.vDeltaL;
        ppbDsp->mix.vR = ppbUser->mix.vR;
        ppbDsp->mix.vDeltaR = ppbUser->mix.vDeltaR;
        ppbDsp->mix.vAuxAL = ppbUser->mix.vAuxAL;
        ppbDsp->mix.vDeltaAuxAL = ppbUser->mix.vDeltaAuxAL;
        ppbDsp->mix.vAuxAR = ppbUser->mix.vAuxAR;
        ppbDsp->mix.vDeltaAuxAR = ppbUser->mix.vDeltaAuxAR;
        ppbDsp->mix.vAuxBL = ppbUser->mix.vAuxBL;
        ppbDsp->mix.vDeltaAuxBL = ppbUser->mix.vDeltaAuxBL;
        ppbDsp->mix.vAuxBR = ppbUser->mix.vAuxBR;
        ppbDsp->mix.vDeltaAuxBR = ppbUser->mix.vDeltaAuxBR;
        ppbDsp->mix.vAuxBS = ppbUser->mix.vAuxBS;
        ppbDsp->mix.vDeltaAuxBS = ppbUser->mix.vDeltaAuxBS;
        ppbDsp->mix.vS = ppbUser->mix.vS;
        ppbDsp->mix.vDeltaS = ppbUser->mix.vDeltaS;
        ppbDsp->mix.vAuxAS = ppbUser->mix.vAuxAS;
        ppbDsp->mix.vDeltaAuxAS = ppbUser->mix.vDeltaAuxAS;
    }
    if (sync & AX_SYNC_USER_ITDTARGET) {
        ppbDsp->itd.targetShiftL = ppbUser->itd.targetShiftL;
        ppbDsp->itd.targetShiftR = ppbUser->itd.targetShiftR;
    } else if (sync & AX_SYNC_USER_ITD) {
        ppbDsp->itd.flag = ppbUser->itd.flag;
        ppbDsp->itd.bufferHi = ppbUser->itd.bufferHi;
        ppbDsp->itd.bufferLo = ppbUser->itd.bufferLo;
        ppbDsp->itd.shiftL = ppbUser->itd.shiftL;
        ppbDsp->itd.shiftR = ppbUser->itd.shiftR;
        ppbDsp->itd.targetShiftL = ppbUser->itd.targetShiftL;
        ppbDsp->itd.targetShiftR = ppbUser->itd.targetShiftR;
        p32 = (u32*)pvpb->itdBuffer;
        *p32 = 0;
        p32++;
        *p32 = 0;
        p32++;
        *p32 = 0;
        p32++;
        *p32 = 0;
        p32++;
        *p32 = 0;
        p32++;
        *p32 = 0;
        p32++;
        *p32 = 0;
        p32++;
        *p32 = 0;
        p32++;
        *p32 = 0;
        p32++;
        *p32 = 0;
        p32++;
        *p32 = 0;
        p32++;
        *p32 = 0;
        p32++;
        *p32 = 0;
        p32++;
        *p32 = 0;
        p32++;
        *p32 = 0;
        p32++;
        *p32 = 0;
        p32++;
    }
    if (sync & AX_SYNC_USER_UPDATE) {
        ppbDsp->update.updNum[0] = ppbUser->update.updNum[0];
        ppbDsp->update.updNum[1] = ppbUser->update.updNum[1];
        ppbDsp->update.updNum[2] = ppbUser->update.updNum[2];
        ppbDsp->update.updNum[3] = ppbUser->update.updNum[3];
        ppbDsp->update.updNum[4] = ppbUser->update.updNum[4];
        if (pvpb->updateCounter) {
            p32 = (u32*)&__AXUpdates[pvpb->index];
            p32_2 = (u32*)&pvpb->updateData;
            for (i = pvpb->updateCounter; i; i--) {
                *p32 = *p32_2;
                p32++;
                p32_2++;
            }
        }
    }
    if (sync & AX_SYNC_USER_DPOP) {
        p16 = (u16*)&ppbDsp->dpop;
        p16_2 = (u16*)&ppbUser->dpop;
        *p16 = *p16_2;
        p16++;
        p16_2++;
        *p16 = *p16_2;
        p16++;
        p16_2++;
        *p16 = *p16_2;
        p16++;
        p16_2++;
        *p16 = *p16_2;
        p16++;
        p16_2++;
        *p16 = *p16_2;
        p16++;
        p16_2++;
        *p16 = *p16_2;
        p16++;
        p16_2++;
        *p16 = *p16_2;
        p16++;
        p16_2++;
        *p16 = *p16_2;
        p16++;
        p16_2++;
        *p16 = *p16_2;
        p16++;
        p16_2++;
    }
    if (sync & AX_SYNC_USER_VEDELTA) {
        ppbUser->ve.currentVolume = ppbDsp->ve.currentVolume;
        ppbDsp->ve.currentDelta = ppbUser->ve.currentDelta;
    } else if (sync & AX_SYNC_USER_VE) {
        ppbDsp->ve.currentVolume = ppbUser->ve.currentVolume;
        ppbDsp->ve.currentDelta = ppbUser->ve.currentDelta;
    }
    if (sync & AX_SYNC_USER_FIR) {
        ppbDsp->fir.numCoefs = ppbUser->fir.numCoefs;
        ppbDsp->fir.coefsHi = ppbUser->fir.coefsHi;
        ppbDsp->fir.coefsLo = ppbUser->fir.coefsLo;
    }
    if (sync & (AX_SYNC_USER_LOOP | AX_SYNC_USER_LOOPADDR | AX_SYNC_USER_ENDADDR | AX_SYNC_USER_CURRADDR)) {
        if (sync & AX_SYNC_USER_LOOP) {
            ppbDsp->addr.loopFlag = ppbUser->addr.loopFlag;
        }
        if (sync & AX_SYNC_USER_LOOPADDR) {
            *(u32*)&ppbDsp->addr.loopAddressHi = *(u32*)&ppbUser->addr.loopAddressHi;
        }
        if (sync & AX_SYNC_USER_ENDADDR) {
            *(u32*)&ppbDsp->addr.endAddressHi = *(u32*)&ppbUser->addr.endAddressHi;
        }
        if (sync & AX_SYNC_USER_CURRADDR) {
            *(u32*)&ppbDsp->addr.currentAddressHi = *(u32*)&ppbUser->addr.currentAddressHi;
        } else {
            *(u32*)&ppbUser->addr.currentAddressHi = *(u32*)&ppbDsp->addr.currentAddressHi;
        }
    } else if (sync & AX_SYNC_USER_ADDR) {
        p32 = (u32*)&ppbDsp->addr;
        p32_2 = (u32*)&ppbUser->addr;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
    } else {
        ppbUser->addr.currentAddressHi = ppbDsp->addr.currentAddressHi;
        ppbUser->addr.currentAddressLo = ppbDsp->addr.currentAddressLo;
    }
    if (sync & AX_SYNC_USER_ADPCM) {
        p32 = (u32*)&ppbDsp->adpcm;
        p32_2 = (u32*)&ppbUser->adpcm;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
        *p32 = *p32_2;
        p32++;
        p32_2++;
    }
    if (sync & AX_SYNC_USER_SRCRATIO) {
        ppbDsp->src.ratioHi = ppbUser->src.ratioHi;
        ppbDsp->src.ratioLo = ppbUser->src.ratioLo;
    } else if (sync & AX_SYNC_USER_SRC) {
        ppbDsp->src.ratioHi = ppbUser->src.ratioHi;
        ppbDsp->src.ratioLo = ppbUser->src.ratioLo;
        ppbDsp->src.currentAddressFrac = ppbUser->src.currentAddressFrac;
        ppbDsp->src.last_samples[0] = ppbUser->src.last_samples[0];
        ppbDsp->src.last_samples[1] = ppbUser->src.last_samples[1];
        ppbDsp->src.last_samples[2] = ppbUser->src.last_samples[2];
        ppbDsp->src.last_samples[3] = ppbUser->src.last_samples[3];
    }
    if (sync & AX_SYNC_USER_ADPCMLOOP) {
        ppbDsp->adpcmLoop.loop_pred_scale = ppbUser->adpcmLoop.loop_pred_scale;
        ppbDsp->adpcmLoop.loop_yn1 = ppbUser->adpcmLoop.loop_yn1;
        ppbDsp->adpcmLoop.loop_yn2 = ppbUser->adpcmLoop.loop_yn2;
    }
}

void __AXSyncPBs(u32 lessDspCycles) {
    u32 cycles;
    u32 i;
    AXVPB* pvpb;

    __AXNumVoices = 0;
    DCInvalidateRange(__AXPB, sizeof(__AXPB));
    DCInvalidateRange(__AXITD, sizeof(__AXITD));
    cycles = __AXGetCommandListCycles() + 0xAA10 + lessDspCycles;
    for (i = AX_PRIORITY_STACKS - 1; i; i--) {
        for (pvpb = __AXGetStackHead(i); pvpb; pvpb = pvpb->next) {
            if (pvpb->depop) {
                __AXDepopVoice(&__AXPB[pvpb->index]);
            }
            if (pvpb->pb.state == 1 || pvpb->updateCounter != 0) {
                if (pvpb->pb.srcSelect != 2) {
                    cycles += __AXSrcCycles[pvpb->pb.src.ratioHi];
                }
                cycles += __AXMainMixCycles[pvpb->pb.mixerCtrl & 0xF] + __AXAuxMixCycles[(pvpb->pb.mixerCtrl >> 4) & 0x1F] +
                          __AXAuxMixCycles[(pvpb->pb.mixerCtrl >> 9) & 0x1F] + 0x8C;
                if (__AXMaxDspCycles > cycles) {
                    __AXServiceVPB(pvpb);
                } else {
                    AXPB* ppb;

                    ppb = &__AXPB[pvpb->index];
                    if (ppb->state == 1) {
                        __AXDepopVoice(&__AXPB[pvpb->index]);
                    }
                    pvpb->pb.state = ppb->state = ppb->update.updNum[0] = ppb->update.updNum[1] = ppb->update.updNum[2] =
                        ppb->update.updNum[3] = ppb->update.updNum[4] = 0;
                    __AXPushCallbackStack(pvpb);
                }
            } else {
                __AXServiceVPB(pvpb);
            }
            pvpb->sync = 0;
            pvpb->depop = 0;
            pvpb->updateMS = pvpb->updateCounter = 0;
            pvpb->updateWrite = pvpb->updateData;
        }
    }
    __AXRecDspCycles = cycles;
    for (pvpb = __AXGetStackHead(0); pvpb; pvpb = pvpb->next) {
        if (pvpb->depop) {
            __AXDepopVoice(&__AXPB[pvpb->index]);
        }
        pvpb->depop = 0;
        __AXPB[pvpb->index].state = __AXPB[pvpb->index].update.updNum[0] = __AXPB[pvpb->index].update.updNum[1] =
            __AXPB[pvpb->index].update.updNum[2] = __AXPB[pvpb->index].update.updNum[3] =
                __AXPB[pvpb->index].update.updNum[4] = 0;
    }
    DCFlushRange(__AXPB, sizeof(__AXPB));
    DCFlushRange(__AXITD, sizeof(__AXITD));
    DCFlushRange(__AXUpdates, sizeof(__AXUpdates));
}

u32 __AXGetPBs(void) {
    return (u32)&__AXPB;
}

void __AXSetPBDefault(AXVPB* p) {
    p->pb.state = 0;
    p->pb.itd.flag = 0;
    p->sync = AX_SYNC_USER_STATE | AX_SYNC_USER_ITD | AX_SYNC_USER_UPDATE;
    p->updateMS = p->updateCounter = 0;
    p->updateWrite = p->updateData;
    p->pb.update.updNum[0] = p->pb.update.updNum[1] = p->pb.update.updNum[2] = p->pb.update.updNum[3] =
        p->pb.update.updNum[4] = 0;
}

void __AXVPBInit(void) {
    u32 i;
    AXPB* ppb;
    AXPBITDBUFFER* ppbi;
    u16* ppbu;
    AXVPB* pvpb;

    __AXMaxDspCycles = OS_BUS_CLOCK / 400;
    __AXRecDspCycles = 0;
    BUFFER_MEMSET(__AXPB, sizeof(__AXPB));
    BUFFER_MEMSET(__AXITD, sizeof(__AXITD));
    BUFFER_MEMSET(__AXVPB, sizeof(__AXVPB));
    for (i = 0; i < AX_MAX_VOICES; i++) {
        ppb = &__AXPB[i];
        ppbi = &__AXITD[i];
        ppbu = &__AXUpdates[i][0];
        pvpb = &__AXVPB[i];
        pvpb->index = i;
        pvpb->updateWrite = pvpb->updateData;
        pvpb->itdBuffer = ppbi;
        __AXSetPBDefault(pvpb);
        if (i == AX_MAX_VOICES - 1) {
            pvpb->pb.nextHi = pvpb->pb.nextLo = ppb->nextHi = ppb->nextLo = 0;
        } else {
            pvpb->pb.nextHi = (u16)((u32)(ppb + 1) >> 16);
            pvpb->pb.nextLo = (u16)(u32)(ppb + 1);
            ppb->nextHi = (u16)((u32)(ppb + 1) >> 16);
            ppb->nextLo = (u16)(u32)(ppb + 1);
        }
        pvpb->pb.currHi = (u16)((u32)ppb >> 16);
        pvpb->pb.currLo = (u16)(u32)ppb;
        ppb->currHi = (u16)((u32)ppb >> 16);
        ppb->currLo = (u16)(u32)ppb;
        pvpb->pb.itd.bufferHi = (u16)((u32)ppbi >> 16);
        pvpb->pb.itd.bufferLo = (u16)(u32)ppbi;
        ppb->itd.bufferHi = (u16)((u32)ppbi >> 16);
        ppb->itd.bufferLo = (u16)(u32)ppbi;
        pvpb->pb.update.dataHi = (u16)((u32)ppbu >> 16);
        pvpb->pb.update.dataLo = (u16)(u32)ppbu;
        ppb->update.dataHi = (u16)((u32)ppbu >> 16);
        ppb->update.dataLo = (u16)(u32)ppbu;
        pvpb->priority = 1;
        __AXPushFreeStack(pvpb);
    }
    DCFlushRange(__AXPB, sizeof(__AXPB));
}

void AXSetVoiceSrcType(AXVPB* p, u32 type) {
    BOOL old;
    AXPB* ppb;

    old = OSDisableInterrupts();
    ppb = &p->pb;
    switch (type) {
    case 0:
        ppb->srcSelect = 2;
        break;
    case 1:
        ppb->srcSelect = 1;
        break;
    case 2:
        ppb->srcSelect = 0;
        ppb->coefSelect = 0;
        break;
    case 3:
        ppb->srcSelect = 0;
        ppb->coefSelect = 1;
        break;
    case 4:
        ppb->srcSelect = 0;
        ppb->coefSelect = 2;
        break;
    }
    p->sync |= AX_SYNC_USER_SRCSELECT;
    OSRestoreInterrupts(old);
}

void AXSetVoiceState(AXVPB* p, u16 state) {
    BOOL old;

    old = OSDisableInterrupts();
    p->pb.state = state;
    p->sync |= AX_SYNC_USER_STATE;
    if (state == 0) {
        p->depop = 1;
    }
    OSRestoreInterrupts(old);
}

void AXSetVoiceType(AXVPB* p, u16 type) {
    BOOL old;

    old = OSDisableInterrupts();
    p->pb.type = type;
    p->sync |= AX_SYNC_USER_TYPE;
    OSRestoreInterrupts(old);
}

void AXSetVoiceItdOn(AXVPB* p) {
    BOOL old;

    old = OSDisableInterrupts();
    p->pb.itd.flag = 1;
    p->pb.itd.shiftL = p->pb.itd.shiftR = p->pb.itd.targetShiftL = p->pb.itd.targetShiftR = 0;
    p->sync &= ~AX_SYNC_USER_ITDTARGET;
    p->sync |= AX_SYNC_USER_ITD;
    OSRestoreInterrupts(old);
}

void AXSetVoiceItdTarget(AXVPB* p, u16 lShift, u16 rShift) {
    BOOL old;

    old = OSDisableInterrupts();
    p->pb.itd.targetShiftL = lShift;
    p->pb.itd.targetShiftR = rShift;
    p->sync |= AX_SYNC_USER_ITDTARGET;
    OSRestoreInterrupts(old);
}

void AXSetVoiceAddr(AXVPB* p, AXPBADDR* addr) {
    BOOL old;
    u32* p32;
    u32* p32_2;

    p32 = (u32*)&p->pb.addr;
    p32_2 = (u32*)addr;
    old = OSDisableInterrupts();
    *p32 = *p32_2;
    p32++;
    p32_2++;
    *p32 = *p32_2;
    p32++;
    p32_2++;
    *p32 = *p32_2;
    p32++;
    p32_2++;
    *p32 = *p32_2;
    p32++;
    switch (addr->format) {
    case 0:
        break;
    case 10:
        *p32 = 0;
        p32++;
        *p32 = 0;
        p32++;
        *p32 = 0;
        p32++;
        *p32 = 0;
        p32++;
        *p32 = 0;
        p32++;
        *p32 = 0;
        p32++;
        *p32 = 0;
        p32++;
        *p32 = 0;
        p32++;
        *p32 = 0x08000000;
        p32++;
        *p32 = 0;
        break;
    case 25:
        *p32 = 0;
        p32++;
        *p32 = 0;
        p32++;
        *p32 = 0;
        p32++;
        *p32 = 0;
        p32++;
        *p32 = 0;
        p32++;
        *p32 = 0;
        p32++;
        *p32 = 0;
        p32++;
        *p32 = 0;
        p32++;
        *p32 = 0x01000000;
        p32++;
        *p32 = 0;
        break;
    }
    p->sync &= ~(AX_SYNC_USER_LOOP | AX_SYNC_USER_LOOPADDR | AX_SYNC_USER_ENDADDR | AX_SYNC_USER_CURRADDR);
    p->sync |= AX_SYNC_USER_ADDR | AX_SYNC_USER_ADPCM;
    OSRestoreInterrupts(old);
}

void AXSetVoiceLoop(AXVPB* p, u16 loop) {
    BOOL old;

    old = OSDisableInterrupts();
    p->pb.addr.loopFlag = loop;
    p->sync |= AX_SYNC_USER_LOOP;
    OSRestoreInterrupts(old);
}

void AXSetVoiceLoopAddr(AXVPB* p, u32 address) {
    BOOL old;

    old = OSDisableInterrupts();
    p->pb.addr.loopAddressHi = address >> 16;
    p->pb.addr.loopAddressLo = address;
    p->sync |= AX_SYNC_USER_LOOPADDR;
    OSRestoreInterrupts(old);
}

void AXSetVoiceEndAddr(AXVPB* p, u32 address) {
    BOOL old;

    old = OSDisableInterrupts();
    p->pb.addr.endAddressHi = address >> 16;
    p->pb.addr.endAddressLo = address;
    p->sync |= AX_SYNC_USER_ENDADDR;
    OSRestoreInterrupts(old);
}

void AXSetVoiceAdpcm(AXVPB* p, AXPBADPCM* adpcm) {
    BOOL old;
    u32* p32;
    u32* p32_2;

    p32 = (u32*)&p->pb.adpcm;
    p32_2 = (u32*)adpcm;
    old = OSDisableInterrupts();
    *p32 = *p32_2;
    p32++;
    p32_2++;
    *p32 = *p32_2;
    p32++;
    p32_2++;
    *p32 = *p32_2;
    p32++;
    p32_2++;
    *p32 = *p32_2;
    p32++;
    p32_2++;
    *p32 = *p32_2;
    p32++;
    p32_2++;
    *p32 = *p32_2;
    p32++;
    p32_2++;
    *p32 = *p32_2;
    p32++;
    p32_2++;
    *p32 = *p32_2;
    p32++;
    p32_2++;
    *p32 = *p32_2;
    p32++;
    p32_2++;
    *p32 = *p32_2;
    p32++;
    p32_2++;
    p->sync |= AX_SYNC_USER_ADPCM;
    OSRestoreInterrupts(old);
}

void AXSetVoiceSrc(AXVPB* p, AXPBSRC* src) {
    BOOL old;
    u16* p16;
    u16* p16_2;

    p16 = (u16*)&p->pb.src;
    p16_2 = (u16*)src;
    old = OSDisableInterrupts();
    *p16 = *p16_2;
    p16++;
    p16_2++;
    *p16 = *p16_2;
    p16++;
    p16_2++;
    *p16 = *p16_2;
    p16++;
    p16_2++;
    *p16 = *p16_2;
    p16++;
    p16_2++;
    *p16 = *p16_2;
    p16++;
    p16_2++;
    *p16 = *p16_2;
    p16++;
    p16_2++;
    *p16 = *p16_2;
    p16++;
    p16_2++;
    p->sync &= ~AX_SYNC_USER_SRCRATIO;
    p->sync |= AX_SYNC_USER_SRC;
    OSRestoreInterrupts(old);
}

void AXSetVoiceSrcRatio(AXVPB* p, f32 ratio) {
    u32 r;
    BOOL old;

    old = OSDisableInterrupts();
    ratio = 65536.0f * ratio;
    r = (u32)ratio;
    if ((u32)ratio > 0x40000) {
        r = 0x40000;
    }
    p->pb.src.ratioHi = r >> 16;
    p->pb.src.ratioLo = r;
    p->sync |= AX_SYNC_USER_SRCRATIO;
    OSRestoreInterrupts(old);
}

void AXSetVoiceAdpcmLoop(AXVPB* p, AXPBADPCMLOOP* adpcmloop) {
    BOOL old;
    u16* p16;
    u16* p16_2;

    p16 = (u16*)&p->pb.adpcmLoop;
    p16_2 = (u16*)adpcmloop;
    old = OSDisableInterrupts();
    *p16 = *p16_2;
    p16++;
    p16_2++;
    *p16 = *p16_2;
    p16++;
    p16_2++;
    *p16 = *p16_2;
    p16++;
    p16_2++;
    p->sync |= AX_SYNC_USER_ADPCMLOOP;
    OSRestoreInterrupts(old);
}

u32 AXGetMaxDspCycles(void) {
    return __AXMaxDspCycles;
}

u32 AXGetDspCycles(void) {
    return __AXRecDspCycles;
}

/* The original object ends with the constants of two sqrt inlines from math.h that nothing in
   it calls (0x80339740..0x80339760), as the AXFX reverbs do. Kept by hand so .sdata2 is
   whole. */
#pragma push
#pragma force_active on
const double __ax_sqrt_half_0 = 0.5;
const double __ax_sqrt_three_0 = 3.0;
const double __ax_sqrt_half_1 = 0.5;
const double __ax_sqrt_three_1 = 3.0;
#pragma pop
