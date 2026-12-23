#include "game.h"

typedef void (*AuxCallback)(void *data, void *context);

typedef struct FxSlot {
    u8 pad0[2];
    s16 bus;
    u8 pad4[8];
    u8 reverbHi[0x1EC - 0xC];
    u8 reverbStd[0x340 - 0x1EC];
    u8 chorus[0x3DC - 0x340];
    u8 delay[0x43C - 0x3DC];
    u8 reverbHiDpl2[1];
} FxSlot;

extern s32 lbl_802D95C4[];
extern char lbl_8020525C[];
void OSReport();
s32 AXFXReverbHiInit(void *);
void AXFXReverbHiCallback(void *, void *);
s32 AXFXReverbStdInit(void *);
void AXFXReverbStdCallback(void *, void *);
s32 AXFXChorusInit(void *);
void AXFXChorusCallback(void *, void *);
s32 AXFXDelayInit(void *);
void AXFXDelayCallback(void *, void *);
s32 AXFXReverbHiInitDpl2(void *);
void AXFXReverbHiCallbackDpl2(void *, void *);
void AXRegisterAuxACallback(AuxCallback callback, void *context);
void AXRegisterAuxBCallback(AuxCallback callback, void *context);

s32 fn_8012005C(FxSlot *slot, s32 type)
{
    s32 result;
    AuxCallback callback;
    void *context;

    switch (type) {
    case 1:
        result = AXFXReverbHiInit(slot->reverbHi);
        callback = AXFXReverbHiCallback;
        context = slot->reverbHi;
        break;
    case 2:
        result = AXFXReverbStdInit(slot->reverbStd);
        callback = AXFXReverbStdCallback;
        context = slot->reverbStd;
        break;
    case 3:
        result = AXFXChorusInit(slot->chorus);
        callback = AXFXChorusCallback;
        context = slot->chorus;
        break;
    case 4:
        result = AXFXDelayInit(slot->delay);
        callback = AXFXDelayCallback;
        context = slot->delay;
        break;
    case 5:
        if (lbl_802D95C4[0] != 2) {
            OSReport(lbl_8020525C);
            return 1;
        }
        result = AXFXReverbHiInitDpl2(slot->reverbHiDpl2);
        callback = AXFXReverbHiCallbackDpl2;
        context = slot->reverbHiDpl2;
        break;
    default:
        result = 0;
        callback = NULL;
        context = NULL;
        break;
    }
    if (result != 1) {
        return 1;
    }
    if (slot->bus == 0) {
        AXRegisterAuxACallback(callback, context);
    } else {
        AXRegisterAuxBCallback(callback, context);
    }
    return 0;
}
